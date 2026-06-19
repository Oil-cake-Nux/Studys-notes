- # **自定义特性（Custom Attribute）**（也称为注解）

  - 自定义特性的定义：

    ```C#
    // 继承Attribute，成为自定义特性
    class NewEntityObject : Attribute 
    {
        // 特性的字段：存储一个对象实例
        public object instance;
    
        // 特性的构造函数：接收一个Type参数
        public NewEntityObject(Type t)
        {
            Debug.Log("NewEntityObject 被构造");
            // 根据传入的Type，创建对应的类的实例，存到instance字段中
            instance = Activator.CreateInstance(t);
        }
    }
    ```

  - 使用逻辑：使用自定义特性时，需要在**目标（类 / 方法 / 属性等）的前面**，用`[特性名(构造参数)]`的格式 “标记” 目标。

    ```c#
    //当这个类被编译后，反射可以识别到它被NewEntityObject标记过
    // 用[NewEntityObject(...)]标记这个类
    // 括号里的参数会传递给特性的构造函数（这里传入了MyEntiyObject的Type）
    [NewEntityObject(typeof(MyEntiyObject))]
    public class MyEntiyObject
    {
        public MyEntiyObject()
        {
            Debug.Log("MyEntiyObject的构造函数被调用");
        }
    }
    ```


# 对Dots的初始理解

DOTS 可以把它理解成：**Unity 为了“海量对象 + 高性能（更吃 CPU/缓存/多线程）”而做的一套“数据优先”的运行体系**。它不是一个单独的功能点，而是一组技术/包的组合（Data-Oriented Technology Stack），核心是 **ECS（Entities）+ Job System + Burst**。

- 为什么Dots面对海量对象是更加高效？
  高效的内存分配需要做到以下两点：

  - 减少频繁的申请和释放内存
  - 减少向OS频繁的申请大小不同的内存块，也就是减少内存碎片

  而UnityDots在面对大量的Entity数据内存分配时会使用Chunk，每次分配的Chunk的大小是固定的，并且Chunk间的地址也是连续的。统一的Chunk内只能存储一种ArchType。

------

## 1) DOTS 的核心思想：把“对象”换成“数据块 + 批处理”

传统 Unity（GameObject + MonoBehaviour）更像“**每个对象带一堆脚本，逐个 Update**”。

DOTS/ECS 更像“**把所有对象的同类数据排成一片片连续内存，然后系统一次性批处理**”，这样：

- CPU 缓存命中更好（连续内存）
- 更容易并行（Job System）
- **Burst 是 Unity 的 AOT 编译器**：把 Job/部分系统代码编译成高性能本机码（SIMD/向量化、减少函数开销），提升 CPU 性能。

------

## 2) ECS 三件套分别是什么？

### Entity（实体）

- **Entity 本质上只是一个 ID**（一个“句柄”），自己不带逻辑、不带类型。
- 它“是什么”，完全由它身上挂了哪些组件（Component）决定。

### Component（组件）

- **纯数据**（比如 Position、Velocity、Health……），通常是 struct（IComponentData）。
- 不在组件里写行为逻辑；逻辑放到 System 里统一处理。

### 组件的继承

组件可以继承多种Data接口：IComponentData、IBufferElementData、IEnableableComponent

```c#
/// <summary>当前生命值</summary>
public struct CharacterCurrentHitPoints : IComponentData
{
    public int Value;
}

/// <summary>
/// “本帧受到的伤害”动态缓冲（DynamicBuffer）：
/// - 多个攻击者可能在同一帧命中同一个角色
/// - 先把伤害逐条写到 buffer
/// - 最后统一结算（ProcessDamageThisFrameSystem）并 Clear()
/// </summary>
public struct DamageThisFrame : IBufferElementData
{
    public int Value;
}
```

#### IBufferElementData接口

如下所示，表示创建了一个元素类型为DamageThisFrame 的动态缓冲（可以理解为动态数组）

所以在得到某个实体的该组件后，可以通过如下所示往动态缓冲中添加元素。

```c#
public struct DamageThisFrame : IBufferElementData {
    public int Value; 
}

//往动态缓冲中添加元素
playerDamageBuffer.Add(new DamageThisFrame { Value = 10 });
```



### System（系统）

- System 负责“规则/逻辑”，它会**查询一批满足条件的实体**（比如同时拥有 Position+Velocity 的所有实体），然后批量更新它们。

------

## 3) Archetype 是什么？为什么它很关键？

你可以把 **Archetype** 理解为：

> “某一类实体的**组件组合清单**（比如：{Position, Velocity, Health}）”。

Unity 的 EntityManager 会追踪所有实体的“组件组合”，每一种独特组合就是一个 archetype。([docs.unity3d.com](https://docs.unity3d.com/Packages/com.unity.entities%401.0/manual/concepts-entities.html?utm_source=chatgpt.com))

这带来一个非常重要的存储结构：

#### Chunk（块）

- ECS 会把**同一个 Archetype 的实体**放在同一种内存布局的 **Chunk** 里（连续内存块）。
- 当某个 archetype 的 chunk 满了，EntityManager 会创建新 chunk；chunk 里最后一个实体被移走时 chunk 会销毁。
  <img src="D:\Documentation\uinty笔记\assets\image-20260603170359697.png" alt="image-20260603170359697" style="zoom: 80%;" />

**为什么你会经常听到“结构性改变很贵”？**

因为一旦你给实体“增/删组件”，它的 archetype 变了，通常就意味着它要从一个 chunk **搬家**到另一个 chunk（内存拷贝 + 索引更新），这就叫 structural change，会影响性能。

解决方法：
可以使用继承自”IEnableableComponent“的组件，可以用 `SetComponentEnabled` 进行启用/禁用，而不用频繁的Add/Remove，同时 ECS 在 Query 匹配时把“禁用的组件”当作“不存在”。

#### Chunk中的ArchType释放时的逻辑：

Chunk内的Entity的ArchType是相同的，也就是每个数据大小是相同的，所以可以依据Chunk的起始地址很容易的获取到任意一个数据。当一个Entity销毁时就可以标注该Entity的数据所在的位置为0，然后当有新的Entity生成时，会优先使用为0的。

------

## 4) DOTS 在运行时到底怎么跑？（从编辑器到帧循环）

按时间顺序大概是这样：

### A. 编辑器阶段：Authoring → Baking

你在场景里放的通常还是 GameObject（方便编辑）。
==DOTS 用 **Baking** 把 GameObject 的“作者数据（authoring data）”转换成运行时的 Entities 数据，并写入 entity scenes。==
也就是使用Baking可以将继承自MonoBehavior的组件（称为Authoring类）转化为继承自IComponenData的结构体，然后再Add到一个Entity上

- **FullBaking（全量Baking）和Incremental Baking（增量Baking）**

  > **Full Baking（全量烘焙）**:是 Unity DOTS 中，对指定范围内（整个场景、单个预制体或所有 Authoring 对象）的所有`Authoring`类进行完整、无差别的扫描和从0重新烘焙的过程。在SubScene中点击Reimport也会触发一次FullBaking
  >
  > **Incremental Baking（增量Baking）**：仅修改过的`Authoring`对象 / 对应实体进行重新Baking。

看到的 Baker、Baking System 这些名词，它们就是“怎么从 MonoBehaviour/组件读数据，写到 Entity *的组件上*”。

#### **Bake机制的工作方式**

- 当Unity进行Baking时，**每个GameObject会生成一个主实体（Primary Entity）**
- 同一个GameObject上的所有Authoring组件都共享这个主实体

### B. 运行时：World → Systems 更新

- **World**：ECS 的“世界/容器”。所有实体都属于某个 world。
- **EntityManager**：每个 world 都有一个 EntityManager，负责创建/销毁实体、增删组件、查询等管理操作。
- **Systems**：每帧（或固定步）按顺序运行一组 systems，对满足条件的实体批处理。

------

## 5) 用一句话记住这些概念的关系

> **Entity（ID） + Components（数据） → 决定 Archetype（组件组合） → 同 Archetype 的实体被装进 Chunk（连续内存） → System 按查询批量处理 Chunk 里的数据。**

------

## 6) 学习 DOTS 时最常踩的 3 个坑（提前避雷）

1. **把 ECS 当“另一个 MonoBehaviour 写法”**：ECS 的优势来自“批处理 + 数据布局”，不是语法新。
2. **频繁做 structural changes**（运行中疯狂 Add/Remove 组件）：会导致实体搬家，性能波动。
3. **Authoring/Baking 没弄清**：场景里看到的 GameObject ≠ 运行时真正跑的 Entity（尤其是 SubScene / Entity Scene）。

# SubScene

SubScene 是 DOTS/Entities 里一个非常核心的“桥梁组件”——**用来把一个普通 Unity Scene（里面放 GameObject 方便编辑）在 Baking 过程中转换成可流式加载的 Entity Scene**，并且让你在主场景里用一个组件来**引用、加载/卸载、编辑**这块实体内容。

也就是在SubScene 中会将GameObject转化为Entity+Component的形式

------

## 1) SubScene 解决的是什么问题？

在 DOTS 的工作流里经常是：

- **主场景（Main Scene）**：放相机、UI、管理器、少量 GameObject（或者少量实体入口）。
- **SubScene**：放大量要转成 Entities 的内容（地形块、建筑、单位刷怪点、海量实例等）。

SubScene 的好处：

1. **编辑方便**：你仍然在子场景里用 GameObject/Prefab 方式搭建。
2. **运行高效**：进入 Play / Build 时，这个子场景会被 Baking 成 Entity Scene（内部按 Chunk/Archetype 的高效布局去加载）。
3. **可流式加载**：你可以像“地图分块/关卡块”一样，按需加载或卸载 SubScene（非常适合大世界、关卡切片、海量对象）。

------

## 2) SubScene 组件面板每个字段是什么意思？

1、Scene Asset（场景资源）

- 这里引用的是一个 **.unity 子场景文件**（例如你这里的 `MoonEntityScene`）。
- SubScene 本体所在的主场景会把它当成“一个可加载的实体场景入口”。

2、Hierarchy Color（层级颜色）

- 只是编辑器显示用：给 Hierarchy 里这块 SubScene 的条目上色，便于区分哪些对象属于哪个 SubScene。

3、Auto Load Scene（自动加载）

- 勾上：进入 Play 或运行时，会**自动加载**这个 SubScene 对应的 Entity Scene。
- 不勾：你需要自己在代码里加载（适合“进门才加载某区块”的流式世界）。

4、Open SubScenes（打开的子场景）

- **Open**：你正在编辑 `MoonEntityScene` 的内容（它会像子关卡一样展开可编辑）
- **Close**：你停止编辑它，但它仍然作为“实体场景入口”存在
- **Auto Load Scene 勾上**：一运行就把 `MoonEntityScene` 转换后的实体内容加载进 World

# System

## 1) System 是什么？（它在 ECS 里扮演的角色）

在 ECS 里，**System = 行为/规则的执行者**。

- **Entity**：只是 ID
- **Component**：纯数据
- **System**：每帧（或固定步）运行，**用 Query 找到一批实体，然后批量读写它们的组件数据**（常常还会调度 Job 并行跑）。

可以把 System 理解为传统 MonoBehaviour 的：

- `Update()` + `FixedUpdate()` + “遍历一堆对象”的合体
   但区别是：System 不会“挨个对象调用”，而是“按组件组合批处理”。

## 2) 托管 System vs 非托管 System（Managed vs Unmanaged）

在 Entities 里常见两类 System 写法：

- A. 托管 System（Managed）：`SystemBase`
  特点：**是 class**，实现SystemBase，由 .NET 托管堆管理，可能产生 GC。
- B. 非托管 System（Unmanaged）：`ISystem`
  特点：**是 struct**，实现ISystem，不在托管堆上，生命周期和数据由 ECS 管理（更轻、更可控、更偏性能/数据导向）。

相同点：都可以重写OnCreate（创建的时候调用一次）、OnUpdate（每帧调用执行）、OnDestroy（销毁的时候调用一次）三个函数。

## SystemAPI

1、在 DOTS 里，“查询一批实体”有两种主流写法：

- **写法A：`SystemAPI.Query<...>()`**
   `SystemAPI.Query<...>()` 返回的是**可枚举的查询迭代器**，不是一个“实体集合对象”，更适合“直接 foreach 遍历组件”。
- **写法B：`SystemAPI.QueryBuilder()...Build()`**
   更适合“我要先得到一个 Query 对象，然后对 Query 做更多操作”，比如：
  - `ToEntityArray()` 拿到实体列表
  - `CalculateEntityCount()` 统计数量
  - `ToComponentDataArray<T>()` 批量取某个组件数组
  - 把 Query 保存起来复用（更高级用法）

# SystemGroup

### 什么是 SystemGroup？

在 DOTS/Entities 里，**SystemGroup（系统组）就是“装系统的系统”**。

- 它本身也是一种 System（通常是 `ComponentSystemGroup`）。
- 它的职责不是处理实体数据，而是：
  1. **管理一批子 System**
  2. **决定它们的更新顺序**（先跑谁、后跑谁）
  3. 在每帧更新时，**按顺序调用组内的子 System 更新**。



<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260103163836911.png" alt="image-20260103163836911" style="zoom:80%;" />

如下图所示：就为默认世界下的三个SystemGroup：图标的意思如下下图
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260103163648910.png" alt="image-20260103163648910" style="zoom: 80%;" />
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260103164134408.png" alt="image-20260103164134408" style="zoom: 50%;" />

# BlobAsset

在 Unity DOTS（Entities）里，**BlobAsset（Binary Large Object）是一块“不可变（只读）+ 非托管（unmanaged）”的二进制数据**，专门用来存放**大量、共享、运行时不需要改动**的数据（比如查表、路径点、配置表、网格顶点、动画曲线采样、导航图等）。

它的核心价值就四句话：

- **只读/不可变** → 可以安全并行访问（线程安全）
- **只能包含非托管值类型** → Burst 兼容、序列化/反序列化更快[Unity Manual](https://docs.unity3d.com/Packages/com.unity.entities%401.0/manual/blob-assets-concept.html)
- **以“可直接放进内存的格式（memory-ready）”存储** → 加载/流式更高效
- 使用BlobArray<T>、BlobPtr<T>、BlobString可以用来存放

## BlobArray<T>、BlobPtr<T>、BlobString是什么

- BlobArray<T>：
  Blob 资产里的“只读数组”。它不是 `T[]`，而是存放在 blob 里的连续数据段，带 `Length` 和索引器。创建时要用 `BlobBuilder.Allocate` 分配长度。，
- BlobPtr<T>：
  Blob 资产内部的“指向 blob 内某个 struct/字段/数组 的指针包装”。它不是 C# 托管指针，而是用相对偏移实现，支持 `IsValid`、`Value`，必要时还能拿 `GetUnsafePtr()`。
- BlobString：
  存放在 blob 里的**不可变 UTF-8 字符串**。它提供 `Length`、`ToString()`，也可以 `CopyTo` 拷到 native 容器。

## BlobAsset的创建与使用

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260103213815059.png" alt="image-20260103213815059" style="zoom:50%;" />

```c#
struct MarketData
{
    public float PriceOranges;
    public float PriceApples;
}

BlobAssetReference<MarketData> CreateMarketData()
{
    // 创建一个新的BlobAsset构建器，它将使用临时内存来构造Blob资源。Allocator.Temp为临时内存
    var builder = new BlobBuilder(Allocator.Temp);

    //在构建器的临时内存（Allocator.Temp）中创建并初始化一个MarketData类型的根对象
    //并将创建的该对象的引用直接赋值给marketData，marketData相当于原始MarketData根对象别名
    ref MarketData marketData = ref builder.ConstructRoot<MarketData>();
	
    // 现在为构造好的根对象填充数据：
    // 苹果与橙子的价格采用公认的2:1比例进行设定。
    marketData.PriceApples = 2f;
    marketData.PriceOranges = 4f;

    //需要调用CreateBlobAssetReference()将所有数据（根对象 + 分配的非根数据）拷贝到Allocator.Persistent（持久化内存）中，才能生成可用的BlobAssetReference。
    var result = builder.CreateBlobAssetReference<MarketData>(Allocator.Persistent);

    // 确保释放构建器本身，以释放其所有内部占用的内存。
    builder.Dispose();
    return result;
}
```



## 相关API

- `BlobBuilder.Allocate()` 核心定义与作用

  > `BlobBuilder.Allocate<T>()`的核心作用是：**在`BlobBuilder`的临时内存（`Allocator.Temp`）中，为指定类型`T`分配一块连续的内存空间，并返回该内存空间的`ref`引用（直接指向原始内存，但在为BlobArray分配内存时返回的不是ref，是BlobBuilderArray<T>），用于构建 BlobAsset 中「非根对象」的数据**。

# ECB

### 1. 什么是 ECB？

在 DOTS 中，为了保证高性能和多线程安全，你**不能**在系统（System）遍历实体的时候直接修改实体的结构。

例如，当你正在用 `foreach` 循环 10,000 个小兵时，如果你直接在循环里把其中一个删掉（DestroyEntity），这会破坏内存布局，导致 CPU 缓存失效甚至报错。

**ECB 的作用就是：** 它允许你在 Job 或 System 运行期间，把“创建、销毁、添加/删除组件”这些操作**记录**下来，等当前阶段结束（到一个安全的时间点）后，由 Unity 统一执行这些操作。

### 2. 为什么要用 ECB？

- **线程安全：** 在 `IJobEntity` 这种并行任务中，多个线程不能同时修改实体结构。
- **性能优化：** 将所有的结构改变（Structural Changes）集中在一起处理，可以减少同步点（Sync Points），从而提高效率。
- **逻辑解耦：** 让你在逻辑处理阶段只关注“该做什么”，而不必担心内存布局。

# IJobEntity

`IJobEntity` 是 Unity DOTS（Entities）里的一种 **Job 写法**：用来把“对一批实体做同样的处理”变成 **可 Burst 编译 + 可并行调度** 的高性能任务。

可以把它理解成：

> **把 foreach 遍历实体的逻辑，写成一个可以多线程跑的函数**。
>
> 在Mono的框架下实现所有敌人追随角色移动需要为每个敌人挂载一个脚本用来控制敌人的该行为，而job只需要写一个就可以控制所有敌人，并行处理所有敌人的向角色移动的逻辑。

有如下IJobEntity的struct。功能是控制

```c#
[BurstCompile]//表示：让 Unity Burst 编译器把这个 Job（或系统方法）编译成高性能的本机代码。但有很多限制条件
[WithAll(typeof(EnemyTag))]//限制这个 Job 只会处理包含EnemyTag组件的实体。
public partial struct EnemyMoveToPlayerJob : IJobEntity
{
    public float2 PlayerPosition;

    private void Execute(ref CharacterMoveDirection direction, in LocalTransform transform)
    {
        var vectorToPlayer = PlayerPosition - transform.Position.xy;
        direction.Value = math.normalize(vectorToPlayer);
    }
}
```

## Job调度的三种方式

**只有在System的`OnUpdate`中构造并调度Job，Job才会执行。**

1）**Schedule()** - 单线程执行单线程

```c#
state.Dependency = job.Schedule(state.Dependency);
```

2)**ScheduleParallel()** - 并行执行（需要确保Job是线程安全的）

```c#
state.Dependency = job.ScheduleParallel(state.Dependency);
```

3)**Run()** - 立即在主线程执行（调试用）

```c#
job.Run(); // 立即执行，阻塞主线程
```

# API

## AddComponentAPI

### 1) Baker 阶段（Baking）：`Baker<T>.AddComponent(...)`

你在 `Authoring` 的 `Baker` 里用的就是这一类（把 GameObject 转 Entity 时加组件）。

**常见几种：**

1.1 添加“无数据组件”（Tag）

```
AddComponent<EnemyTag>(entity);
```

1.2 添加“带数据组件”（直接给值）

```
AddComponent(entity, new CharacterMoveSpeed { Value = authoring.MoveSpeed });
```

1.3 添加“可启用组件”并设置 Enabled 状态

```
AddComponent<DestroyEntityFlag>(entity);
SetComponentEnabled<DestroyEntityFlag>(entity, false);
```

1.4 添加 Buffer（动态数组组件）

```
AddBuffer<DamageThisFrame>(entity);
```

> ✅ Baker 阶段的 AddComponent 是“转换时”加，运行时不会再执行。

### 3) 运行时排队加（最推荐）：

`EntityCommandBuffer.AddComponent(...)`（ECB）

这是 DOTS 推荐的方式：**现在记录，之后统一执行**，最安全。

3.1 加 Tag

```
ecb.AddComponent<EnemyTag>(entity);
```

3.2 加带数据组件（直接给值）

```
ecb.AddComponent(entity, new CharacterMoveSpeed { Value = 5f });
```

3.3 加 Buffer（并可追加元素）

```
ecb.AddBuffer<DamageThisFrame>(entity);
// 或者：var buf = ecb.AddBuffer<DamageThisFrame>(entity); buf.Add(...)
```

------

### 4) Job 并行结构变化：

`EntityCommandBuffer.ParallelWriter.AddComponent(...)`

当你在 **IJobEntity / IJobChunk** 里并行创建/修改结构时，不能用普通 ECB，要用 `ParallelWriter`。

典型形态（示意）：

```
ecbParallel.AddComponent<EnemyTag>(sortKey, entity);
ecbParallel.AddComponent(sortKey, entity, new CharacterMoveSpeed { Value = 5f });
```

> 你当前脚本里不一定用到了，但“刷大量怪/大量掉落物”时经常会用。

------

### 5) 用 Query 一次性给一批实体加组件：

`EntityManager.AddComponent(EntityQuery, ComponentType)`

这是“批处理式”的：给某个 Query 匹配到的所有实体统一加组件。

```
var q = SystemAPI.QueryBuilder().WithAll<EnemyTag>().Build();
state.EntityManager.AddComponent(q, typeof(DestroyEntityFlag));
```

> ⚠️ 这是立即结构变化，同样要注意时机（通常在合适的系统组/不在遍历冲突时使用）。

## ComponentLookup<T>

作用：为指向整个 World 中“所有实体的 T 组件存储”的访问句柄，如下方所示PlayerLookup就可以当作整个PlayerTag集合的访问入口。

- 更简单的理解是把它理解为字典，Key值就是Entity

```c#
//变量的声明
ComponentLookup<ASPathfindingRequester> AllRequesters;
ComponentLookup<LocalTransform> AllLocalTransforms;
ComponentLookup<ASPathfindingResult> AllPathfindingResults;

[BurstCompile]
public void OnCreate(ref SystemState state)
{
    	//变量的初始化
       AllRequesters = state.GetComponentLookup<ASPathfindingRequester>();
       AllPathfindingResults = state.GetComponentLookup<ASPathfindingResult>(true); // 只读
       AllLocalTransforms = state.GetComponentLookup<LocalTransform>(true);         // 只读
}
//然后就可以通过AllRequesters[entitya],来获取entitya的AllRequesters组件了
//注：虽然你在 `OnCreate` 实例化了它，但**不能直接用**。因为 ECS 的内存布局是动态变化的。你必须在每次使用它的那一帧的 `OnUpdate` 里，先调用下面这行代码：
// 在 OnUpdate 中更新它的内部数据指针
AllRequesters.Update(ref state); 

///
///
public ComponentLookup<PlayerTag> PlayerLookup = SystemAPI.GetComponentLookup<PlayerTag>();
public ComponentLookup<EnemyCooldownExpirationTimestamp> CooldownLookup = SystemAPI.GetComponentLookup<EnemyCooldownExpirationTimestamp>();

//以实体collisionEvent.EntityA为key查找集合中的PlayerTag组件，也就是查找实体中的组件。
PlayerLookup.HasComponent(collisionEvent.EntityA)
    
//使用EnemyCooldownExpirationTimestamp组件集合的引用来设置某实体的该组件的启用或关闭
CooldownLookup.SetComponentEnabled(enemyEntity, true);
```



## SystemAPI

1）API 1：`SystemAPI.GetSingleton<T>()`

- **核心作用**：DOTS 中用于**获取场景 / 世界中「唯一存在」的单例组件（Singleton Component）的专用 API**，返回`T`类型的组件实例（值拷贝，无 GC 开销）。
- **关键特性**：

1. 泛型参数`T`必须是「单例组件」—— 即整个 DOTS 世界中仅存在一个实例的组件（要么是 DOTS 内置核心组件，要么是开发者手动标记为单例的组件），若不存在或存在多个，运行时会报错。
2. 仅能在 DOTS 的`System`（`ISystem`/`SystemBase`）中调用，依赖 DOTS 世界的组件查询能力，无法在`MonoBehaviour`中直接使用。
3. 返回值是值类型拷贝（`SimulationSingleton`是`struct`），但因为是单例，拷贝的是唯一的核心上下文数据，无数据一致性问题，且无 GC 开销。

2）、

# 项目逻辑

## 1、CharacterAuthoring相关

角色和敌人预制体都挂载了该脚本，负责两者的一些共性，角色移动方向CharacterMoveDirection、移动速度CharacterMoveSpeed、面朝向FacingDirectionOverride、最大生命值CharacterMaxHitPoints、当前生命值CharacterCurrentHitPoints、本帧收到的伤害DamageThisFrame。

## 2、怪物生成相关逻辑

怪物生成器上挂载这生成脚本，该脚本中拖动赋值了怪物预制体和清场Boss预制体，会在该脚本中Bake成Ecs结构。生成怪物和清场Boss都是通过ecb.Instantiate(Prefab);

### 清场逻辑

因为在foreach时涉及到实体的生成和销毁，所以创建一个下一帧初执行的ECB。然后foreach找到所有的怪物生成器实体Entity(实际只有一个实体)，如果到达了清场倒计时（ReaperSpawnTimer<=0),使用ECB在距离玩家一定距离的地方实例化一个清场Boss。
然后找寻所有带EnemyTag组件的怪物实体，并装进一个数组中，然后销毁该数组。完成清场。

```c#
var enemyQuery = SystemAPI.QueryBuilder().WithAll<EnemyTag>().Build();
//state.WorldUpdateAllocator 是一个 分配器（Allocator），用于给 ToEntityArray 这种临时 Native 容器
//可以把它理解成：“给我一块只在本次 World Update（本帧更新）有效的临时内存，用完自动回收。”
var enemies = enemyQuery.ToEntityArray(state.WorldUpdateAllocator);
ecb.DestroyEntity(enemies);
```

生成怪物的逻辑也在该foreach中，判断是否需要清场后就是生成怪物的逻辑，倒计时到-->生成怪物--> 重置倒计时。

## 3、怪物逻辑

怪物除了有CharacterAuthoring上的一些组件外，还有EnemyAttackData组件，包含攻击力和攻击冷却事件。敌人是否可攻击标志EnemyCooldownExpirationTimestamp，Enabled=true：在冷却中，不能攻击、还有宝石预制体GemPrefab。
在该脚本中还会给实体挂在上DestroyEntityFlag组件，当该组件为true时，就代表死亡

1）跟随玩家的逻辑：
构建了一个跟随玩家移动的Job，并使用“state.Dependency = moveToPlayerJob.ScheduleParallel(state.Dependency);”并行执行该job

2）碰撞攻击玩家的逻辑：
还构建了一个碰撞扣玩家血量的Job，在该碰撞Job的Execute中，会检测所用的携带CollisionEvent组件的Entity，每当发生碰撞时都会调用该Execute，筛选碰撞信息，是否是一个玩家一个怪物，然后判断怪物实体的攻击是否处于冷却中，如果在冷却中，则什么都不执行，如果不在冷却中，则将伤害值存入玩家的伤害缓冲中

## 4、扣血逻辑

已知角色和敌人预制体都挂载了该脚本CharacterAuthoring，而角色和敌人都有扣血行为。所以扣血逻辑在该脚本中实现。

在System中索引出所有具有CharacterCurrentHitPoints，DamageThisFrame组件的实体，然后遍历该实体的存储扣血的动态缓冲，并进行扣血，最后清空动态缓冲。

如果血量低于0，则DestroyEntityFlag组件Enabled为true。然后会在DestroyEntitySystem脚本中处理带有死亡标记的实体。

## 5、死亡后处理的逻辑，DestroyEntitySystem类

在扣血逻辑中，当血量低于0时，会将实体的DestroyEntityFlag组件Enabled为true，也就是标记为死亡状态。在DestroyEntitySystem类中会找到所有为死亡状态的实体，如果是玩家，则通过GameUIController单例将游戏结束的UI面板激活，如果是敌人，则使用ecb来生成掉落物。最后销毁死亡的实体。

## 6、收集宝石

宝石收集是通过与玩家的Trigger进行判定的，逻辑基本与碰撞扣血相同，通过ITriggerEventsJob获取触发的两个实体，然后将玩家实体的GemsCollectedCount宝石计数组件的值+1.并将玩家实体的UpdateGemUIFlag组件Enabled为true（目的是通知UI刷新宝石数量，真正的刷新逻辑在GameUIController类中）。

## 7、相机跟随逻辑

在ECS架构中，不能直接搜索场景相机的Transform，所以用一个 Mono 单例当“桥”，为相机挂在一个单例，这样就可以随时访问相机的Transform。然后就可以将角色的位置传给相机。

## 8、角色攻击逻辑

1）如何找寻找最近的敌人？

- 范围检测使用的是Unity自带的API功能，首先需要传入检测区域和被检测物所在层级,然后创建存放被检测物的列表overlapHits ，调用代码进行检测

```c#
var aabbInput = new OverlapAabbInput
{
    //检测区域
    Aabb = new Aabb { Min = minDetectPosition, Max = maxDetectPosition },
    //检测层级
    Filter = attackData.CollisionFilter
};

var overlapHits = new NativeList<int>(state.WorldUpdateAllocator);
if (!physicsWorldSingleton.OverlapAabb(aabbInput, ref overlapHits))
{
    continue;
}
```

- 然后遍历存放被检测物的overlapHits ，通过位置计算出距离角色最近的敌人

```C#
var maxDistanceSq = float.MaxValue;
var closestEnemyPosition = float3.zero;

foreach (var overlapHit in overlapHits)
{
    var curEnemyPosition = physicsWorldSingleton.Bodies[overlapHit].WorldFromBody.pos;
    var distanceToPlayerSq = math.distancesq(spawnPosition.xy, curEnemyPosition.xy);

    if (distanceToPlayerSq < maxDistanceSq)
    {
        maxDistanceSq = distanceToPlayerSq;
        closestEnemyPosition = curEnemyPosition;
    }
}
```

- 最后朝向该方向使用ecb生成子弹。

## 9、血条跟随逻辑

1）血条的显示：

血条UI预制体已经拖给了PlayAuthoring脚本，因此可以直接将该预制体Baking角色的component，然后在ISystem中实例化出该预制体才会显示出来。

2）血条的跟随

对于血条UI，我们只需要更新它的位置和血条Slider。所以实例化血条后，为角色新加一个组件PlayerWorldUI来保存血条UI的Transform和Slider，然后使用如下脚本进行更新就可以了

```C#
foreach (var (transform, worldUI, currentHitPoints, maxHitPoints)
         in SystemAPI.Query<LocalToWorld, PlayerWorldUI, CharacterCurrentHitPoints, CharacterMaxHitPoints>())
{
    worldUI.CanvasTransform.Value.position = transform.Position;

    var healthValue = (float)currentHitPoints.Value / maxHitPoints.Value;
    worldUI.HealthBarSlider.Value.value = healthValue;
}
```

# 模拟面试

## Q1（架构 + DOTS落地）

你先用 **2~3 分钟**概述一下这个割草项目的整体架构：

1. **哪些模块是 DOTS/ECS 做的**（Enemy、Gem、Spawner、寻敌、伤害结算、拾取等），哪些仍然是 **MonoBehaviour/Hybrid**（UI、特效、动画、输入等）？你为什么要这样拆分？
2. 如果我问你：**ECS 世界里“数据”和“表现”是怎么解耦的**？举一个你项目里的具体例子（比如 Enemy 的组件数据怎么驱动 Sprite/Animator/特效）。
3. 你在 UI 里用了暂停/弹窗控制（比如 `PauseMenu`、`AbilitySelectionDialog` 里通过 `Time.timeScale` 暂停，并在弹窗动画里用 `Time.unscaledDeltaTime` 保证动画不受暂停影响）。

- 你解释一下：为什么弹窗动画必须用 `unscaledDeltaTime`？
- 这种“暂停策略”有哪些坑（比如 DOTS 的系统更新、粒子、协程、输入、Tween/动画）？你在项目里是怎么处理的？ PauseMenu AbilitySelectionDialog DialogBox

1. 延展：如果我们要把这个项目做成**移动端**，并要求**低端机同时 5000+ 敌人 + 10000 掉落物**仍能稳定 60FPS：

- 你认为瓶颈最可能在哪？（CPU：寻敌/碰撞/遍历？还是渲染：Overdraw/批次？）
- 你会按什么优先级做优化？列 3~5 条你会立刻做的改造。

1）敌人的生成逻辑、敌人朝向玩家移动的逻辑、角色索敌逻辑、碰撞受伤逻辑、敌人死亡掉落逻辑都是使用ECS做的，而角色的输入、UI的控制依旧是Mono。为什么这样拆分我不知道怎么回答。

**DOTS/ECS 适合“高频 + 海量对象 + 可并行”的事情**
 你项目里：敌人生成/移动、子弹/碰撞、索敌、伤害结算、掉落与回收——都是 **每帧要处理成千上万实体**，而且能写成“对一批同类数据做同样的计算”，非常适合 **Jobs + Burst + 连续内存(Chunk)** 来榨干 CPU。

2）什么是“解耦”

解耦就是：**数据怎么存、怎么变化**，和 **怎么显示/怎么播特效** 分开。

- **数据层**：只描述“现在是什么状态”（HP、速度、位置、是否死亡、伤害累计……）
- **表现层**：看到数据变化后，决定“播什么”（受击闪白、飘字、死亡特效、掉落动画……）

ECS 里的典型解耦方式

- **Component 只放数据，不写逻辑**
- **System 批处理数据变化**
- **表现系统/桥接系统**根据数据变化去驱动渲染/特效（或者由渲染系统自动根据组件渲染）

用你项目的一个“标准回答例子”

你可以这样说：

> “比如敌人受伤/死亡：伤害来源先写入 Damage Buffer（数据），结算系统统一在一帧内累计并扣血（逻辑），当 HP<=0 时只打一个‘Dead/Disabled’标记或 EnableableComponent 关掉（状态）。掉落/回收由 ECB 在统一时机执行（结构变化）。表现层只需要监听/读取‘死亡标记/状态’，去播死亡特效和掉落表现。这样战斗仿真和表现不会互相硬依赖，扩展新特效也不影响结算逻辑。”

3）暂停 / unscaledDeltaTime 为什么必须用？有哪些坑？怎么处理？

你项目里是这样的（我按你现有脚本来讲）：

- `PauseMenu`：暂停时 `Time.timeScale = 0`，恢复时 `Time.timeScale = 1`。
- `AbilitySelectionDialog`：打开时也会 `Time.timeScale = 0`，并把 `pauseMenu.TimeIsFrozen = true`，避免暂停按钮把 timeScale 再改乱；关闭时恢复 timeScale 并解除冻结。
- `DialogBox` 的弹窗打开动画用的是 `Time.unscaledDeltaTime`，所以就算 timeScale=0，弹窗动画也能播放。`DialogBox.OpenAnimation()` 里就是这么写的。

为什么必须用 `unscaledDeltaTime`

因为 `Time.deltaTime` 会乘上 `timeScale`：

- timeScale=0 → deltaTime=0 → 动画 t 永远不增长 → 弹窗永远打不开/卡住
   而 `unscaledDeltaTime` 不受 timeScale 影响，所以 UI 动画能正常跑。

4）此问题我会尝试作答：正确的说法（你可以这么讲）

- DOTS 确实把数据放进 Chunk，减少对象开销，但当实体数巨大时：
  1. **每帧遍历的数据量**（内存带宽）会成为瓶颈
  2. **结构变化**（增删组件/Instantiate/Destroy）会导致同步点和性能抖动
  3. **物理事件/广相**在海量碰撞体下会很贵
  4. **渲染**（尤其 2D 大量 Sprite 的 overdraw/批次/材质变化）常常是最终瓶颈

如果要移动端 5000+ 敌人 + 10000 掉落物稳定 60FPS，你可以按这个顺序答：

1. **先干掉结构变化抖动**
   - 用 EnableableComponent / Disabled 代替 Destroy/Instantiate
   - 用 ECB 统一回收/掉落/生成（你简历里写“双 ECB 管线”就是亮点：把结构变化集中在固定时机执行）
2. **索敌/碰撞做空间裁剪**
   - 不做全量 O(N²) 最近敌人
   - 用网格/Spatial Hash/分区，或者限制索敌半径并做分桶
   - 掉落拾取同理：用触发器事件 + 分区减少检查量
3. **组件瘦身 + 减少每帧读写**（减少带宽）
   - 组件字段尽量小（不要把一堆“很少用”的数据塞在热组件里）
   - 热路径组件尽量保持连续访问
   - Buffer/事件做“批处理结算”（你用 Damage Buffer 做帧内累计就是这一类）
4. **物理成本控制**
   - 能不用全物理就不用：子弹命中可以用自定义检测/简化碰撞体
   - 降低参与物理的数量：只让“近玩家/屏幕内”实体参与高精度碰撞
5. **渲染层面（移动端很关键）**
   - 降 Overdraw：减少透明叠层、控制特效数量、屏幕外裁剪
   - 材质/纹理合批（SpriteAtlas / 统一材质）
   - 远处实体降频更新或直接不渲染

你最后可以加一句“结果导向”的话：

> “优化目标会用 Profiler + Entities Profiler + Frame Debugger 定位，先保证稳定帧时间，再追求峰值。”

## 连续问答

1. **EnableableComponent 为什么比 Add/Remove 组件快？它解决了什么问题？**
   **Add/Remove 是结构性变化（Structural Change）**：会导致实体 **Archetype 改变**，从一个 Chunk **搬到另一个 Chunk**，还可能触发同步点，影响并行调度与遍历稳定性。

   **IEnableableComponent 只是“启用位/掩码”变化**：组件仍然在原来的 Archetype/Chunk 内，只是 Query 默认会跳过 disabled 的那部分实体（或组件），**不触发搬迁**，对 cache/并行更友好。

2. **你说“双 ECB 管线”，为什么要双？分别在哪个时机 Playback？怎么避免依赖顺序错误？**
   在本项目中，敌人实体会有一个标记自身是否死亡的组件，当该组件Enable=true时，会销毁敌人并生成宝石，应该是销毁敌人，再生成宝石，因此使用一个本帧末执行的ECB和下帧初开始执行的ECB处理该两件事。
   **明确规定“谁先谁后”的生命周期**：

   - 本帧末销毁敌人
   - **下一帧初创建掉落**

3. Damage Buffer 的结构是什么？为什么用 Buffer 而不是直接改 HP？怎么避免同一帧多次扣血的竞态？
   可以把Damage Buffer看成是一个动态可变长数组。因为每帧角色可能会受到多次碰撞伤害，所以在每帧末统一处理角色HP会更加节省性能。

   为什么不用“直接改 HP”：

   1. **物理事件 Job 并行触发**，多个命中同时写 HP 容易出现写冲突/竞态
   2. Buffer 的 `Add`（在同一实体 buffer 上）在你这种事件流模型里更好组织（并且最终统一在单线程/确定阶段结算）

   怎么避免竞态：

   - 在碰撞/触发 Job 里**只写入 DamageBuffer**（不改 HP）
   - 在 `ProcessDamageThisFrameSystem` 里**统一遍历结算 HP**，然后 `Clear()`
   - 所以不会出现“同一帧多个线程同时写 HP”的数据竞争。

4. 你索敌怎么做的？复杂度多少？是否做空间划分？
   索敌使用的是Unity自带的API，OverlapAabb（索引范围和所在层级，ref 被索引实体的容器）。就可以找出范围内所有的该层级的实例，然后再遍历实体找出与角色相聚最近。查询阶段接近 O(logN + k)，我自己没有做网格，但是该API会做空间划分。

5. 你碰撞用 Unity Physics 的事件流：TriggerEvents / CollisionEvents 里你怎么过滤层？怎么减少事件量？
   CollisionEvents 是用于处理敌人碰撞玩家的逻辑的，在发生碰撞后会得到发生碰撞的两个实例，判断实例是否为一个玩家一个敌人，否则直接忽略。而TriggerEvents 是处理玩家拾取经验的逻辑的，当触发后，会判断发生触发的两个实例是否为一个玩家一个宝石，是的话就执行拾取逻辑，否则直接略过。

   **第一层：物理层过滤**（减少事件量的关键）

   - 用 CollisionFilter（BelongsTo / CollidesWith）让**不可能交互的对象根本不产生事件**（这比在 Job 里 if 过滤更省）。

   **第二层：减少参与物理的对象数量**

   - 远离玩家或屏幕外的掉落物/敌人：禁用碰撞体或禁用实体
   - 子弹如果很多：可用简化碰撞体、降低触发频率、或非物理的自定义检测

6. 你生成/回收实体是 Instantiate/Destroy 还是 Disabled/复用？如何保证不会“幽灵碰撞体/重复掉落”？
   是Instantiate/Destroy，第二问不知道。

7. Burst 下哪些写法不能用？你遇到过什么 Burst/Job 的坑？

   **Burst 是 Unity 的 AOT 编译器**：把 Job/部分系统代码编译成高性能本机码（SIMD/向量化、减少函数开销），提升 CPU 性能。

   **Burst/Job 的限制**（不能/不建议）：

   1. 不能用托管对象：`class`、`string`、`List<T>`、LINQ、反射、`Debug.Log`（Burst 下不行或会退化）
   2. 不能访问 UnityEngine 大量 API（Transform、GameObject、MonoBehaviour 等）
   3. 不能分配 GC：`new` 托管内存、闭包捕获等
   4. 多线程下不能随便读写共享数据：要用 `NativeContainer`、或 `ComponentLookup/BufferLookup` 并遵守只读/可写规则

8. 你如何做性能 profiling？Entities Profiler 你看哪些指标？（Chunk utilization、Archetype、Structural Changes、System cost）

   **Unity Profiler**：先看 CPU Main Thread 峰值、GC Alloc、Physics、Rendering

   **Entities Profiler**（你提到的这几个就是高频）

   - **System Cost**：哪个 System 最耗时（EnemyMove、Physics、Spawn、Damage 等）
   - **Structural Changes**：是否频繁 Add/Remove/Instantiate/Destroy（尖刺来源）
   - **Archetypes/Chunks**：Archetype 数量是否过多（过多会降低遍历效率）
   - **Chunk Utilization**：Chunk 利用率是否太低（碎片化导致 cache 变差）

   **Frame Debugger / Rendering 分析**：批次、过度绘制、材质切换

9. 你对“Chunk 内存布局/访问模式”的理解是什么？为什么说 DOTS 更 cache-friendly？
    因为每次从内存中读数据到cache中是读一连串数据，因为你使用了该数据，系统会默认你会连续的使用接下来的数据。而chunk就是将同类型实体的组件数据连续的存放在一起，在进行并发处理时cpu需要连续的从chunk中读取数据进行计算，所以chunk中的数据存入cache中后cache的命中率会很高。

10. 你如何处理“暂停”（timeScale=0）对 ECS 系统的影响？哪些系统应该继续跑？
    timeScale=0后，所以的deltatime都会为0，所以，角色敌人的移动，敌人的生成，子弹的发射等都会被暂停。只有一些受Unscaledeltatime的动画会继续跑。

11. 如果要加“击退/减速/中毒 DOT”，你会怎么设计组件与系统，避免写成一堆 if？
    我目前的项目里，角色和敌人都会继承自一个角色类，所以可以在该角色类中添加击退、减速、中毒Enable组件，每个组件有相应的数值和剩余时间，并为每个组件创建对应的Isystem，专门处理对应的逻辑。

12. 如果要上移动端，你的渲染策略是什么？SpriteAtlas、合批、特效预算怎么定？

    **SpriteAtlas + 统一材质**：尽量让同类 sprite 共用材质/atlas，减少 DrawCall

    **控制 Overdraw**：透明叠层是 2D 大敌；减少大面积半透明特效、UI 叠加层

    **特效预算**：

    - 同屏粒子数量上限（比如 2000/5000，看机型）
    - 重要特效保留，远处特效降级/不播

    **裁剪与降频**：屏幕外实体不渲染或低频更新；远处敌人可以降低动画/特效刷新频率

    **池化**：粒子、飘字、受击特效全部对象池（减少创建销毁尖刺）

