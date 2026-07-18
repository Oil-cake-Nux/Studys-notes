# 基本概念

## 什么是渲染管线

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260107131938440.png" alt="image-20260107131938440" style="zoom: 50%;" />

- 将数据分阶段的变为屏幕图像的过程，这里的数据指的是:

  > 1.顶点数据:模型的顶点坐标、法线向量、纹理坐标等等
  > 2.纹理数据:纹理贴图等
  > 3.光照数据:光照参数、光源信息等
  > 等等Unity场景上相关的数据

  这里的分阶段指的是：

  ​	应用阶段——>几何阶段——>光栅化阶段

  ## 应用阶段：

  > 渲染管线(流水线)中的应用阶段
  > 主要是CPU主导的阶段
  > 它为渲染完成的最主要的工作就是提供后续的渲染数据
  > 比如:
  >
  > 顶点、法线、切线、纹理坐标、变换矩阵、材质属性等等
  > 在应用阶段中,我们主要就是按照Unity的规则进行游戏开发即可
  > 我们需要注意的就是关于DrawCall的优化

  ## 几何阶段：

  > 对顶点进行处理,并进行坐标转换,裁剪画面外的图元
  > 最主要完成的就是将模型的顶点从其 本地坐标 转换到最终的 屏幕坐标 中
  > 对于我们来说,我们只要在顶点着色器中进行一些操作就可以带来不同的表现效果的体现
  > 比如:水波纹、布料等等

  ## 光栅化阶段

  > 几何阶段输入到光栅化阶段的数据主要是三角形网格的顶点信息，我们得到的只是三角形网格每条边的两个端点信息，因此需要先计算得到每个片元信息。
  >
  > 然后对片元(像素)进行最终处理
  > 最主要完成的就是确定片元(像素)最终是否渲染到屏幕上
  > 并且确定其的最终渲染的颜色效果
  > 对于我们来说,我们只要在片元着色器中进行一些处理就可以带来不同的表现效果的体现
  > 比如:逼真的水面效果、火焰、黑白、模糊等等效果

# 一、相关数学知识

### 1、平移矩阵

- > 基础变换矩阵的构成如图所示
- <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250902214654185.png" alt="image-20250902214654185" style="zoom: 50%;" />
- > 平移矩阵的构成如下图所示

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250903143058585.png" alt="image-20250903143058585" style="zoom: 33%;" />

> - 平移矩阵只能平移点而不能平移向量，因为(x,y,z,0)为向量，(x,y,z,1)表示点

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250903144011628.png" alt="image-20250903144011628" style="zoom:33%;" />

### 2、旋转矩阵

> - 旋转矩阵的构成

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250903144414777.png" alt="image-20250903144414777" style="zoom:50%;" />

==旋转矩阵为正交矩阵==

### 3、缩放矩阵

> - 缩放矩阵的构成

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250903145147122.png" alt="image-20250903145147122" style="zoom:50%;" />

==缩放矩阵通常不为正交矩阵==

### 4、unity中需要遵守的规则

- 复合运算的运算顺序不同结果不同，因此一般遵守以下规则

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250903145946299.png" alt="image-20250903145946299" style="zoom: 50%;" />

### 5、模型空间-->世界空间的坐标变换  

- 方法一：子坐标空间到父坐标空间的变换

> - Os、Xs、Ys、Zs分别为相对于世界坐标的模型坐标的原点、xyz方向向量(并非一定为单位方向向量，因为可能存在缩放)。a,b,c则为子空间坐标系下的子坐标

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250903161117702.png" alt="image-20250903161117702" style="zoom: 33%;" />

- 方法二：复合运算。开始时模型空间与世界空间相同，计算进行模型空间变化后，模型空间内的某坐标相对世界空间坐标，如下实例

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250903170216308.png" alt="image-20250903170216308" style="zoom: 50%;" />

> - 也可以使用方法1进行计算，只不过需要考虑缩放，也就是在Xs、Ys、Zs乘以对应的缩放倍率。如下图所示

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250903170546884.png" alt="image-20250903170546884" style="zoom: 50%;" />

### 6、世界空间-->观察空间的坐标变换  

- 观察空间与摄像机的模型空间几乎一样，只有z轴方向相反。 

> - 方法一、在得到世界空间坐标下的摄像机的Transform信息后，通过与复合变换矩阵相乘来使其与世界坐标系重合（此时顺序应该是平移、旋转、缩放），进而得出观察空间下的坐标。

### 7、观察空间-->  裁剪空间变换

- 什么是裁剪空间：

  > 坐标取值范围-1~1。
  >
  > ![image-20251107181651760](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251107181651760.png)

- 意义：<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250904141604249.png" alt="image-20250904141604249" style="zoom:50%;" />

- 正交与透视摄像机裁剪示例

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250904142148426.png" alt="image-20250904142148426" style="zoom:50%;" /> 

### 8、裁剪空间-->屏幕空间

- 此部分在片元着色器中进行，前三步在顶点着色器进行

# 二、shader的属性

### 1、shader的组成

- shader的名字、shader的属性、n个子着色器、备用着色器

### 2、shader的名字

> - 修改方法：直接修改Shader文件中"Shader"关键字后的名字即可
> - 路径作用：Shader的名字决定了在材质面板的选择路
>
> 不要使用中文命名shader，建议unity面板上shader的名字与代码中的相同

### 3、shader属性

- #### 作用：

  > 在shader编写时我们经常会用到不同类型的变量或贴图等资源
  >
  > 为了增加shader的可调节性，有些变量不会直接在shader程序中写死而是作为开放的属性显示在我们的材质面板上，供我们使用时调节而这些开放的属性就是通过属性来定义的

- #### shader的属性具有两个特点

  1.可以在材质面板被编辑
  2.可以在后续当作输入变量提供给所有子着色器使用

- #### 数值类型属性

```c
//声明属性的语法规则
// _Name("Display Name",type)= defaultValue[{options}] //Display Name部分不可以使用中文
//示例
_MyInt("MyInt",Int) = 1  //Int型在内部编译时会变成浮点型
_MyFloat("MyFloat", Float) = 0.5
_MyRange("MyRange", Range(1,5)) = 2
```

![image-20250905160533283](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250905160533283.png)

- #### 颜色和向量类型属性

```c
//颜色和向量类型属性
// _Name("Display Name",Color)= (number1,number2,number3,number4)  //RGBA,取值范围0~1
// _Name("Display Name",Vector)= (number1,number2,number3,number4) //XYZW
_MyColor("MyColor", Color) = (0.5,0.5,0.5,1)
_MyVector("MyVector", Vector) = (5,5,5,5)
```

- #### 纹理贴图类型属性

```c
//纹理贴图类型有四种
//1.2D 纹理(最常用的纹理，漫反射贴图、法线贴图都属于2D纹理)
//_Name("pisplay Name",2D)= "defaulttexture"{}
_My2D("My2D",2D) = "white"{}

//2.cube map texture纹理(立方体纹理，由前后左右上下6张有联系的2D贴图拼成的立方体，比如天空盒和反射探针)
//Name("Display Name",Cube)= "defaulttexture"{}
_MyCube("MyCube",Cube) = ""{}

//3.2DArray 纹理(纹理数组，允许在纹理中存储多层图像数据，每层看做一个2D图像，一般使用脚本创建，较少使用，了解即可
//Name("Display Name",2DArray)="defaulttexture"{}
//4.3D纹理(一般使用脚本创建，极少使用，了解即可)
//Name("Display Name",3D)= "defaulttexture"{]
//注意:
//1.关于defaulttexture默认值取值
//不写:默认贴图为空
//white:默认白色贴图(RGBA:1,1,1,1)
//black:默认黑色贴图(RGBA:0,0,0,1)
//gray:默认灰色贴图(RGBA:0.5,0.5,0.5,1)
//bump:默认凸贴图(RGBA:0.5,0.5,1,1),一般用于法线贴图默认贴图
//red:默认红色贴图(RGBA:1,0,0,1)
```

# 三、SubShader子着色器

- 为了适应更多的设备，一个shader中可以存在多个SubShader
  当Unity想要显示一个物体的时候会在Shader文件中去检测这些SubShader语句块，然后选择第一个能够在当前显卡运行的SubShader进行执行。因此在一个Shader当中实现一些高级效果时，为了避免在某些设备上无法执行可能会存在多个SubShader语句块,用于适配这些低端设备。

## SubShader的基本构成

- #### subshader语句块中主要由3部分构成

  > - 1.渲染标签:通过标签来确定什么时候以及如何对物体进行渲染
  > - 2.渲染状态:通过状态来确定渲染时的剔除方式、深度测试方式、混合方式等等内容
  > - 3.渲染通道:具体实现着色器代码的地方(每个subshader语句块中至少有一个渲染通道，可以有多个)

### 标签

- #### Render Queue中显示的意思

```C#
"RenderType"="Opaque"  //
// "Queue" = "Background"
// "Queue" = "Geometry"
// "Queue" = "Transparent"
"Queue" = "Overlay-1" //+号前后不要有空格
```

> - 以下是预先定义好的：

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250905191623066.png" alt="image-20250905191623066" style="zoom:50%;" />

> - 自定义队列：

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250905192359404.png" alt="image-20250905192359404" style="zoom:50%;" />

- #### RenderType常用的unity预先定义好的渲染类型标签值：

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250905200640589.png" alt="image-20250905200640589" style="zoom:50%;" />

- ==一个例子说明RenderType 与RenderQueue 的区别==

> **`RenderType = "Transparent"`**：说明这是一个透明类型的材质（逻辑标识，方便 Unity 或脚本过滤处理）。
>
> **`RenderQueue = Transparent (3000)`**：说明它应该在 **不透明物体之后、UI 之前** 被真正绘制。
>
> `RenderType` 是 **给Unity管理和分组识别用的**。
>
> `RenderQueue` 是 **决定实际渲染顺序的**。

- #### 禁用批处理或LOD效果

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250905210807299.png" alt="image-20250905210807299" style="zoom:50%;" />

- #### 禁止阴影投射

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250905210933251.png" alt="image-20250905210933251" style="zoom: 50%;" />

### 渲染状态

- #### 剔除方式

```c#
// Cull off 	//不剔除，Cube立方体内部也能看到
```

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250905212635322.png" alt="image-20250905212635322" style="zoom:50%;" />

- #### 深度缓冲与深度测试

> - 深度测试流程：A物体与摄像头的距离z值与深度缓冲区内的值比较，若小于等于，则通过深度测试，通过深度测试后可以选择是否写入深度缓冲区。该片元中，在A物体（为半透明物体）通过了深度测试后，会将z值深度写入深度缓冲区中。并且我们也可以控制不写入，来呈现出A的半透明的特性。==开始时深度缓冲内的值被初始化为最大深度值==

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250905215007189.png" alt="image-20250905215007189" style="zoom:50%;" />

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250905215420761.png" alt="image-20250905215420761" style="zoom: 50%;" />

- 混合方式

> - 通过多种颜色叠加到颜色缓冲区，以实现多种效果

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250908105153415.png" alt="image-20250908105153415" style="zoom:50%;" />

### Pass

- Pass的命名、渲染标签、渲染状态、着色器语言部分

```C#
//在其他shader中复用该pass代码
UsePass "TeachShader/Lesson4/MYPASS"
Pass
{
    //1.名字,可以被其他shader复用，如上语句所示
    Name "MyPass"
        ........
        ........
}
```

### Pass中的渲染标签

- Pass中的渲染标签与Subshader中的相同

> - Tags{"标签名1" = "标签值1" "标签名1" = "标签值2"......}

#### 1、Tags{"LightMode" = "标签值"}

- 主要作用：指定了该Pass应该在哪个阶段执行

> //1-1.Always
> 始终渲染;不应用光照
> //1-2.ForwardBase
> 在前向道染中使用;应用环境光、主方向光、顶点/SH 光源和光照贴图
> //1-3.ForwardAdd
> 在前向渲染中使用;应用附加的每像素光源(每个光源有一个通道)
> //1-4.Deferred
> 在延迟渲染中使用;渲染G 缓冲区
> //1-5.ShadowCaster
> 将对象深度渲染到阴影贴图或深度纹理中
> //1-6.MotionVectors
> 用于计算每对象运动矢量
> //1-7.PrepassBase
> 在旧版延迟光照中使用;渲染法线和镜面反射指数
> //1-8.PrepassFinal
> 在旧版延迟光照中使用;通过组合纹理、光照和反光来渲染最终颜色
> //1-9.Vertex
> 当对象不进行光照贴图时在旧版顶点光照渲染中使用;应用所有顶点光源
> //1-10.VertexLMRGBM
> 当对象不进行光照贴图时在旧版顶点光照渲染中使用;在光照贴图为 RGBM 编码的平台上(PC 和游戏主机)
> //1-11.VertexLM
> 当对象不进行光照贴图时在旧版顶点光照渲染中使用;在光照贴图为双 LDR 编码的平台上(移动平台)

#### 2.Tags{"RequireOptions"="标签值”}

- 主要作用:用于指定当满足某些条件时才渲染该Pass

> //目前Unity仅支持
> //Tags{ "RequireOptions" = "SoftVegetation" }
> //仅当Quality窗口中开启了SoftVegetation时才渲染此通道

#### 3.Tags{"PassFlags"="标签值”}

- 主要作用:一个渲染通道Pass可指示一些标志来更改渲染管线向Pass传递数据的方式

> //目前Unity仅支持
> //Tags{ "PassFlags" = "OnlyDirectional" }
> //在 ForwardBase 向前渲染的通道类型中使用时,此标志的作用是仅允许主方向光和环境光/光照探针数据传递到着色器
> //这意味着非重要光源的数据将不会传递到顶点光源或球谐函数着色器变量

### Pass中的渲染状态

> //我们上节课在SubShader语句块中学习的渲染状态同样适用于Pass
> //比如
> //剔除方式决定了 模型正面背面是否能够被渲染
> //深度缓冲和深度测试 决定了景深关系的确定以及透明效果的正确表达等
> //混合方式 决定了透明半透明颜色的正确表现,以及一些特殊颜色效果的表现
> //这些渲染状态都可以在单个Pass中进行设置
> //需要注意的是
> //如果在SubShader语句块中使用会影响之后的所有渲染通道Pass
> //如果在Pass语句块中使用只会影响当前Pass渲染通道,不会影响其他的Pass
>
> //不仅如此,Pass中还可以使用固定管线着色器的命令

### GrabPass命令

# 四、备用的shader

- 会存在所有的Subshader都不能在显卡上执行的情况，此时就会使用备用Shader来进行渲染物体。

## 备用Shader的语法

> //备用Shader的语法非常简单
> //Fallback "Shader名"
> //或者
> //Fallback off
>
> //它的主要作用就是提供“救命稻草”
> //我们一般会使用较为低级的效果作为备用Shade
> //确保对象在低端设备上也能够正常渲染

```c
//备用着色器
Fallback "vertexLit"
```

# 五、shader的编写形式

##  表面着色器

### 表面着色器是什么？

> 表面着色器(Surface Shader)是Unity自己创造的一种着色器代码类型
> //它的本质是对顶点/片元着色器的一层封装
> //它需要的代码量很少,很多工作都帮助我们去完成了
> //但是缺点是渲染的消耗较大,可控性较低
> //它的优点在于,它帮助我们处理了很多光照细节,我们可以直接使用而无需自己计算实现光照细节

### 表面着色器的创建

>我们可以在创建Shader时,选择创建==Standard Surface Shader==
>该种着色器相关代码被放在SubShader语句块中(并非Pass)的 CGPROGRAM和 ENDCG 之间

### 表面着色器的特点 

> 1.直接在SubShader语句块中书写着色器逻辑
> 2.我们不需要关心也不需要使用多个Pass,每个Pass如何渲染,Unity会在内部帮助我们去处理
> 3.可以使用CG或HLSL两种Shader语言去编写Shader逻辑
> 4.代码量较少,可控性较低,性能消耗较高
> 5.适用于处理需要和各种光源打交道的着色器(主机、PC平台时更适用,移动平台需要考虑性能消耗)

## 顶点/片元着色器

我们可以在创建Shader时,选择创建==Unlit Shader==来快速创建顶点/片元着色器模板
顶点/片元着色器的着色器代码是编写在pass语句块中
我们需要自己定义每个Pass需要使用的Shader代码
虽然比起表面着色器来说我们需要编写的代码较多，但是好处是灵活性更高,可控性更强,可以控制更多的渲染细节，也决定对性能影响的高低

### 它的特点是

1.需要在Pass渲染通道中编写着色器逻辑
2.可以使用CG或HLSL两种Shader语言去编与Shader逻辑
3.代码量较多,灵活性较强,性能消耗更可控,可以实现更多渲染细节
4.适用于光照处理较少,自定义渲染效果较多时(移动平台首选)

# 六、CG语句怎么写

## #pragma

1、在顶点/片元着色器中，CG代码写在Pass中的CGPROGRAM--ENDCG之间

2、在真正书写cG代码之前
我们需要先使用 #pragma 声明编译指令
我们目前只学习 指定顶点\片元着色器函数的 编译指令

```C#
//定义实现 顶点/片元着色器 代码的函数名称
//#pragma vertex name(实现顶点着色器的函数名)
//#pragma fragment name(实现片元着色器的函数名)

//一般固定以下方式写
CGPROGRAM
#pragma vertex vert
#pragma fragment frag
v2f vert (appdata v)
{
    v2f o;
    
    return o;
}

fixed4 frag (v2f i) : SV_Target
{
    // sample the texture
    fixed4 col;
    return col;
}
ENDCG
```

>这两个编译指令的作用是将顶点\片元着色器实现定位到两个函数中
>之后我们只需要在这两个函数中书写Shader逻辑即可

## 基础数据类型

```C#
#region 知识点一 基础数据类型
//uint		32为无符号整形
//int		32位整形

//float		32位浮点数 符号:f
//half		16位浮点数 符号:h
//fixed		12位浮点数

//bool		布尔类型
//string	字符串

//sampler 纹理对象句柄
sampler:	通用的纹理采样器,可以用于处理各种不同维度和类型的纹理
sampler1D:	用于一维纹理,通常用于对一维纹理进行采样,例如从左到右的渐变色
sampler2D:	用于二维纹理,最常见的纹理类型之一。它用于处理二维图像纹理,例如贴图
sampler3D:	用于三维纹理,通常用于体积纹理,例如体积渲染
samplerCUBE:用于立方体纹理,通常用于处理环境映射等需要立方体贴图的情况
samplerRECT:用于处理矩形纹理,通常用于一些非标准的纹理映射需求
他们都是用于处理纹理(Texture)数据的数据类型
他们的主要区别是纹理的维度和类型
#endregion

uint ui = 12;
int i = -3;
float f = 1.2f;
half h = 1.2h;
fixed fix = 3.4;

bool b = true;
string str = "123";
```

## 基础复合数据类型

### 数组

```c#
#region 知识点二 基础复合数据类型
//数组:和c#中类似
//-维
int a[4] = {1,2,3,4};
//长度
//a.length

//二维
int b[2][3]= {{1,2,3},{4,5,6}};
//得到数组的行与列
//b.length为2
//b[0].length为3

//结构体
//和C#基本一样
//没有访问修饰符
//结构体声明结束加分号
//一般在函数外声明
#endregion
```

### 向量

```c#
//向量类型属于CG语言的内置数据类型
//内置的向量类型是基于基础数据类型声明的
//向量的最大维度不超过4维
//数据类型可以是任意数值类型
//基本构成
//数据类型2=数据类型2(n1,n2)
//数据类型3=数据类型3(n1,n2,n3)
//数据类型4=数据类型4(n1,n2,n3,n4)
//1、2、3维向量
float2 fvector = float2(1.2,2.3);
fixed3 fixvec = fixed3(3,4,4);
half4 hvec = half4(0,12,2,4);
```

### 矩阵

==不要使用fixed2x3，因为unity没有定义==

```c#
//矩阵类型属于CG语言的内置数据类型

//矩阵的最大行列不大于4,不小于1，数据类型可以是任意数值类型
//数据类型'n'x'm'={n1m1,n1m2,n1m3 ..... }
//数据类型2x2
//数据类型3×3
//数据类型4×4
//向量
float3x3 mf = {1,2,3,4,5,6,7,8,9};
fixed3x3 mfix = {1,2,3,4,5,6,7,8,9};
int2x3 i2x3= {1,2,3,4,5,6};
```

- 使用向量声明矩阵
- 获取矩阵中的元素和二维数组相同

```c#
//使用向量声明矩阵
fixed4x4 f4x4 = {f4,f4,f4,f4};
f4x4 = {fixed4(1,2,3,4),
        fixed4(1,2,3,4),
        fixed4(1,2,3,4),
        fixed4(1,2,3,4)};

//获取矩阵中的元素或行向量
float f = f4x4[0][0];
f4 = f4x4[0];

fixed3x3 f3x3 = f4x4; //从左上角开始自动获取3x3的矩阵
```

### Bool类型

```c#
//bool类型同样可以用于如同向量一样声明
//它可以用于存储一些逻辑判断结果
//比如
float3 a = float3(0.5, 0.0,1.0);
float3 b=float3(0.6, -0.1, 0.9);
boo13 c = a < b;
//运算后向量c的结果为boo13(true,false,false)
```

注：CG中的向量和数组是完全不同的，向量和矩阵是内置的数据类型，而数组则是一种数据结构，不是内置数据类型。

### Swizzle操作符

```C
//利用swizzle提取变量
float4  f4 = float4(1,2,3,4); //xyzw或abgr
float f = f4.x;
//利用swizzle重新排列分量
f4 = f4.wzyx;
f4 = f4.abgr;
//取出部分元素来创建新的向量
fixed3 fv3 = f4.xyz;  //或者使用fixed3 fv3 = f4; ，会自动获取前三位
fixed2 fv2 = fv3.xz;
fixed4 f4_2 = fixed4(fv2,3,4);
f4_2 = fixed4(fv3,4);
```

### 高维转低维

- 高维向量或矩阵000可以用低维装载

```c#
fixed3 fv3 = f4;// 会自动获取前三位
fixed3x3 f3x3 = f4x4; //从左上角开始自动获取3x3的矩阵
```

## 运算符相关

- 比较运算符运算符和c#语言一样
- 数学运算符的使用也和c#中一样，唯一不一样就是CG中取余只能向整数取余 （也就是被取余的数只能是整数）
- 三目（条件）运算符也一样
- 逻辑运算符与c#相同，唯一就是不存在短路情况

> - c#中的短路操作：“3>1||2<1”,当第一个语句为真时，不会判断第二个语句。

## 条件分支语句

- if语句、switch语句与c#一摸一样

## 循环语句

- for循环、while循环、do while循环的使用与c#中一摸一样

==注意：==
在使用它们时要更多的考虑性能消耗
1.尽量少的使用循环语句,如果一定要用要减少次数和复杂度
2.要利用GPU并行性这一特点来替代循环
3.尽量避免复杂的条件分支

## 函数

- 函数的声明和使用几乎和C#中的一样

> void:以void升头,表示没有返回值
> name:函数的名称
> in:表示是输入参数,表示由函数外部传递给函数内部,内部不会修改该参数,只会使用该参数进行计算,允许有多个
> //out:表示是输出参数,表示由函数内部传递给函数的调用者,在函数内部必须对该参数值进行初始化或修改,允许有多个

```c#
void name(in 参数类型 参数名1,in 参数类型 参数名2，out 参数类型 参数名1，out 参数类型 参数名2)
{
    //函数体
}

//声明和使用
void test(in fixed inF，out fixed outF)
{
    outF = inF+10;
}
fixed fix1 = 3.1;
fixed fix2;
test(fix1,fix2);
```

==注意==:

> in和out都可以省略,省略后就没有了in和out相关的限制
>
> 当省略out时，可以和c#一样使用return来作为返回
>
> 虽然可以省略,但是建议大家在编写Shader时不要省略in和out
> 因为他们可以明确参数的传递方式,提高代码的可读性和可维护性
> 可以让我们更容易的理解函数是如何与参数交互的,减少潜在的误解可能

## 语义

- CG语言中提供了 语义 这种特殊关键字用于修饰函数中的传入参数和返回值
  //它的主要作用是让Shader知道从哪里读取数据,并把数据输出到哪里
  //让我们在Shader开发当中可以获取到想要的数据,并且可以把数据传递出去

注意:Unity中只支持CG当中的部分语义

- 应用阶段传递模型数据给顶点着色器时Unity支持的语义，一般在顶点着色器回调函数的传入参数中应用

> //POSITION:
> //模型空间中的顶点位置,通常是float4类型
>
> //NORMAL:
> //世界空间中的顶点法线,通常是float3类型
>
> //TANGENT :
> //顶点切线,通常是float4类型
>
> //TEXCOORDn:TEXCOORDn 是通用插值寄存器,它不一定非得放纹理坐标，我也可以塞自定义数据，系统也不会强制该寄存器中的数据用于何处
> //比如 TEXCOORDO,TEXCOORD1 ..
> //该顶点的纹理坐标,通常是float2或者float4类型
>
> //TEXCOORD0表示第一组纹理坐标,依次类推
> //纹理坐标:也称UV坐标,表示该顶点对应纹理图像上的位置
>
> //COLOR:
> //顶点颜色,通常是fixed4或float4类型

- 顶点着色器---->片元着色器

从顶点着色器传递数据给片元着色器时Unity支持的语义,一般在顶点着色器回调函数的返回值中应用

> //SV_POSITION:
> //裁剪空间中的顶点坐标(必备)
>
> //COLORO:
> //通常用于输出第一组顶点颜色(不是必须的)
>
> //COLOR1:
> //通常用于输出第二组顶点颜色(不是必须的)
>
> //TEXCOORD0~TEXCOORD7:
> //通常用于输出纹理坐标(不是必须的)

## CG内置函数

### 1、数学函数

- 三角函数相关

> //sincos(float x, out s, out c)			该函数同时计算x的sin值和cos值通过s和c进行返回(比分别运算快很多)
> //sin(x)			正弦函数
> //cos(x)			余弦函数
> //tan(x)			正切函数
> //sinh(x)			双曲正弦函数
> //cosh(x)			双曲余弦函数
> //tanh(x)			双曲正切函数
> //asin(x)			反正弦函数,输入参数范围[-1,1],返回[-π/2,π/2]区间的角度值
> //acos(x)			反余弦函数,输入参数范围[-1,1],返回[0,]区间的角度值
> //atan(x)			反正切函数,输入参数范围[-1,1],返回[-π/2,π/2]区间的角度值
> //atan2(y,x)		计算y/x的反正切值。和atan功能一样,只是输入参数不同。atan(x)=atan2(x,1)

- 向量矩阵相关

>  //cross(A,B)		叉乘(注意:传入向量必须是三维向量)
> //dot(A,B)			点乘(注意:传入向量必须是三维向量)
> //mul(M,N)			计算两个矩阵相乘
> //mul(M,v)			计算矩阵和向量相乘
> //mul(v,M)				计算向量和矩阵相乘
> //transpose(M)			M为矩阵,计算M的转置矩阵
> //determinant(m)			计算矩阵的行列式因子

- 数值相关

> //abs(x)		返回输入参数的绝对值
> //ceil(x)		对输入参数向上取整
> //floor(x)		对输入参数向下取整
> //clamp(x,a,b)		如果x小于a，则返回a;x大于b,则返回b;否则,返回x(“夹紧“函数)
> //radians(x)		角度转弧度
> //degrees(x)		弧度转角度
> //max(a,b)		返回最大值
> //min(a,b)		返回最小值
> //sqrt(x)		求x的平方根,x必须大于0
> //pow(x,y)		x的y次方的值
> //round(x)		对x四舍五入
> //rsqrt(x)		x的反平方根,x必须大于0
> //lerp(a,b,f)		差值函数,计算(1-f)*a+b*f 或者a+f*(b-a)的值

### 2、几何函数

> //length(v)		返回一个向量的模长
> //normalize(v)		归一化向量
> //distance(p1,p2)		计算两点之间的距离
> //reflect(I,N)		计算反射光方向向量,I为入射光,N为顶点法向量,。I是指向顶点的,I和N必须被归一化,必须是3维向量
> //refract(I,N,eta)		计算折射向量,I为入射光,N为顶点法向量,eta为折射系数。I是指向顶点的,I和N必须被归一化,必须是3维向量

### 3、纹理函数

> //tex2D(sampler2D tex, float2 s)			二维纹理查询
> //tex2D(sampler2D tex, float2 s, float2 dsdx, float2 dsdy)		使用导数值查询二维纹理
> //tex2D(sampler2D tex, float3 sz)			二维纹理查询,并进行深度值比较
> //tex2D(sampler2D tex, float3 sz, float2 dsdx, float2 dsdy)			使用导数值查询二维纹理,并进行深度值比较
> //tex2Dproj(sampler2D tex, float3 sq)			二维投影纹理查询
> //tex2Dproj(sampler2D tex, float4 szq)			二维投影纹理查询,并进行深度值比较

## CG内置文件

- 类似于头文件，里面会有一些宏、函数、变量、结构体

```c#
//以下语句在CG代码中
#include "UnityCG.cginc"
```

- UnityCG.cginc内置文件中常用的函数

```c#
//1. float3 WorldSpaceViewDir(float4 v)
//   传入模型空间下的顶点位置，返回世界空间中从该点到摄像机的观察方向

//2. float3 UnityWorldSpaceViewDir(flaot4 v)
//   传入世界空间中的顶点位置，返回世界空间中从该点到摄像机的观察方向

//3. float3 ObjSpaceViewDir(float4 v)
//   传入模型空间中的顶点位置，返回模型空间中从该点到摄像机的观察方向

//4. float3 WorldSpaceLightDir(float4 v)
//   (仅用于向前渲染中)
//   传入模型空间中的顶点位置，返回世界空间中该点到光源的光照方向（没有归一化）

//5. float3 UnityWorldSpaceLightDir(float4 v)
//   (仅用于向前渲染中)
//   传入世界空间中的顶点位置，返回世界空间中从该点到光源的光照方向（没有归一化）

//6. float3 ObjSpaceLightDir(float4 v)
//   (仅用于向前渲染中)
//   传入模型空间中的顶点位置，返回模型空间中从该点到光源的光照方向（没有归一化）

//7. float3 UnityObjectToWorldNormal(float3 normal)
//   把法线从模型空间转换到世界空间中

//8. float3 UnityObjectToWorldDir(float3 dir)
//   把方向矢量从模型空间转换到世界空间中

//9. float3 UnityWorldToObjectDir(float3 dir)
//   把方向矢量从世界空间转换到模型空间中   

//10.float4 UnityObjectToClipPos(float4 v)
//   输入模型空间中的顶点位置，返回裁剪空间下的顶点位置
```

- UnityCG.cginc内置文件中常用的结构体

```c#
//1.appdata_base
//用于顶点着色器输入
//顶点位置、顶点法线、第一组纹理坐标

//2.appdata_tan
//用于顶点着色器输入
//顶点位置、顶点法线、顶点切线、第一组纹理坐标
    
//3.appdata_full
//用于顶点着色器输入
//顶点位置、顶点法线、顶点切线、四组(或更多)纹理坐标

//4.appdata_img
// 用于顶点着色器输入
// 顶点位置、第一组纹理坐标

//5.v2f_img
//用于顶点着色器输出
//裁剪空间中的位置,纹理坐标
```

- UnityCG.cginc内置文件中常用的宏(实际以下都是变换矩阵)

```c#
//坐标全间变换顺序
// 模型空间->世界空间->观察空间 ->裁剪空间->屏幕空间

//1.UNITY_MATRIX MVP
// 当前的模型*观察*投影矩阵,用于将顶点/方向向量从模型空间变换到裁剪空间中

//2.UNITY_MATRIX_MV
// 当前的模型*观察矩阵,用于将顶点/方向向量从模型空间变换到观察空间中

//3.UNITY_MATRIX V
// 当前的观察矩阵,用于将顶点/方向向量从世界空间变换到观察空间中

//4.UNITY_MATRIX_P
// 当前的投影矩阵,用于将顶点/方向向量从观察空间变换到裁剪空间中

//5.UNITY_MATRIX_VP
// 当前的观察*投影矩阵,用于将顶点/方向向量从世界空间变换到裁剪空间中

//6.UNITY_MATRIX_T_MV
//UNITY_MATRIX_MV的转置矩阵

//7.UNITY_MATRIX_IT_MV
//UNITY_MATRIX_MV的逆转置矩阵,用于将法线从模型空间变换到观察空间,也可用于得到U

//8.Object2World
// 当前的模型矩阵,用于将顶点/方向矢量从模型空间变换到世界空间

//9.World20bject
// _object2World的逆矩阵,用于将顶点/方向矢量从世界空间变换到模型空间

```



# 七、顶点与片元着色器

## 顶点和片元着色器基本结构

```C#
#pragma vertex myVert
#pragma fragment myFrag


//顶点着色器 回调函数
//POSITION 和 SV_POSITION是CG语言的语义
//POSITION:把模型的顶点坐标填充到输入的参数v当中
//SV_POSITION:顶点着色器输出的内容是裁剪空间中的顶点
//如果没有这些语义来限定输入和输出的参数的话，那麽渲染器就完全不知道用户输入输出的是什么
float4 myVert(float4 v:POSITION):SV_POSITION
{
    //mul是cG语言提供的矩阵和向量的乘法运算函数(就是一个内置的函数)
    //UNITY_MATRIX_MVP为一个变换矩阵
    //return mul(UNITY_MATRIX_MVP,v);//和下边代码一摸一样，只不过新版本进行了封装更新
    return UnityObjectToClipPos(v);
}

//片元着色器 回调函数
//SV_Target:告诉渲染器,把用户输出颜色存储到一个渲染目标中,这里将输出到默认的帧缓存中
fixed4 myFrag():SV_Target
{
    return fixed4(0,0,1,1);
}
```

## CG中变量类型的对应ShaderLab的属性类型

ShaderLab属性类型			CG变量类型
Color, Vector						float4,half4,fixed4
Range, Float, Int					float,half,fixed
2D											sampler2D
Cube										samplerCube
3D											 sampler3D
2DArray								 sampler2DArray

### 如何在CG语句块中使用ShaderLab中声明的属性

- 直接在CG语句块中声明和属性中对应类型的同名变量即可

```c#
Properties
{
   _MyInt("MyInt",int) = 1;
   _MyFloat("MyFloat",float) =3.1;
    _MyColor("MyColor",color) = (0.1,0.1,0.1,0.1)
}

//以下语句在CG代码中
float _MyInt;  
float _MyFloat;
float4 _MyColor;

//此时就可以将属性中的颜色与片元着色器中的返回值相连
fixed4 myFrag():SV_Target
{
    return _MyColor; //将属性映射到CG语言中
}
```

# 八、光照模型

- 光照模型就是用来计算光照效果的数学公式，是业界前辈们探索出来的计算规则

## 逐顶点和逐片元光照

### 知识点一 逐顶点光照

 在哪计算：顶点着色器 回调函数中

```c
    //计算方式：
    //逐顶点光照会在每个物体的顶点上进行光照计算
    //这意味着光照计算只在物体的顶点位置上执行
    //而在顶点之间的内部区域使用插值来获得颜色信息

    //优点：
    //逐顶点光照的计算量较小，通常在移动设备上性能较好，适用于移动游戏等要求性能的场景

    //缺点:
    //照明效果可能不够精细，特别是在物体表面上的细节区域，因为颜色插值可能不足以捕捉到细微的照明变化

    //适用场景：
    //逐顶点光照适用于需要在有限资源下获得较好性能的场景，例如移动游戏
```

- 关于逐顶点光照的插值运算

> 我们只需要了解插值运算的大概规则即可 
>         //假设：
>         //三角面片的三个顶点A、B、C
>         //该三角面片中的任何像素P，首先会计算出它相对于3个顶点的位置权重
>         //然后使用这个权重参与到P点的颜色计算中
>         //PixelColorP = WeightA * ColorA + WeightB * ColorB + WeightC * ColorC

### 知识点二 逐片元光照

在哪计算：片元着色器 回调函数中

        //计算方式：
        //逐片元光照会在每个像素（片元）上进行光照计算
        //这意味着每个像素都会根据其位置、法线、材质等信息独立地进行光照计算
    
        //优点：
        //逐片元光照提供了更高的精细度，可以捕捉到物体表面上的细微照明变化，提供更逼真的效果
    
        //缺点:
        //计算量较大，对于像素密集的场景需要更多的计算资源
    
        //适用场景：
        //逐片元光照通常用于需要高质量照明效果的PC和主机游戏，以及要求视觉逼真度较高的场景

## 兰伯特光照模型

### 兰伯特光照模型基础知识

==两个颜色向量相乘，即为两个颜色叠加==

- 兰伯特光照模型的理论：认为漫反射光的强度仅与入射光的方向和反射点处表面法线的夹角的余弦成正比
-  兰伯特光照模型的公式：漫反射光照颜色 = 光源的颜色 * 材质的漫反射颜色 * max（0, 标准化后物体表面法线向量· 标准化后光源方向向量）

其中：1.标准化后物体表面法线向量· 标准化后光源方向向量 得到的结果就是 cos	
        	2.max(0,cosθ)的目的是避免负数，对于模型背面的部分，认为找不到光，直接乘以0，变为黑色

- 如何在Shader中获取公式中的关键信息

>  //1.光源的颜色
>         //  Lighting.cginc 内置文件中的 _LightColor0
>         //2.光源的方向
>         //  _WorldSpaceLightPos0 表示光源0在世界坐标系下的位置，`_WorldSpaceLightPos0.w == 0` → `xyz` 表示光的方向（适用于方向光）。
>
> `_WorldSpaceLightPos0.w == 1` → `xyz` 表示光的位置（适用于点光/聚光灯）
>
> ​        //3.向量归一化方法
> ​        //  normalize
> ​        //4.取最大值方法
> ​        //  max
> ​        //5.点乘方法
> ​        //  dot
> ​        //6.兰伯特光照模型环境光变量（用于模拟环境光对物体的影响，避免物体阴影部分完全黑暗）
> ​        //  UNITY_LIGHTMODEL_AMBIENT.rgb
> ​        //7.将法线从模型空间转换到世界空间
> ​        //  UnityObjectToWorldNormal

## 兰伯特光照模型-逐顶点光照

```c#
Shader "Unlit/Lambert"
{
    Properties
    {
        //材质的颜色
       _MainColor("MainColor",Color) = (1,1,1,1)
    }
    SubShader
    {
        //设置向前渲染模式ForwardBase，主要是用来处理不透明物体的光照渲染
        Tags { "LightMode"="ForwardBase" }
       

        Pass
        {
            CGPROGRAM
            #pragma vertex vert
            #pragma fragment frag
            //引用对应的内置文件，为了以后的内置变量、结构体使用
            #include "UnityCG.cginc"
            #include "Lighting.cginc"
            
            fixed4 _MainColor;

            struct v2f
            {
                //裁剪空间内的顶点坐标
                float4 pos:SV_POSITION;
                //对应的顶点颜色
                fixed3 color:COLOR;

            };

            v2f vert (appdata_base v)
            {
                v2f v2fData;
                //把模型空间下的顶点坐标转换到裁剪空间
                v2fData.pos = UnityObjectToClipPos(v.vertex);
               //光照颜色
               //_LightColor0

               //模型空间下的法线：v.normal
               //则转化为世界坐标系下的法线为
               float3 normal = UnityObjectToWorldNormal(v.normal);
               //归一化后的光照方向
               float3 lightDir = normalize(_WorldSpaceLightPos0.xyz);

               //有了相关参数可以使用公式计算
               fixed3 color = _LightColor0.rgb*_MainColor.rgb * max(0,dot(normal,lightDir));

               //加上环境光(为了阴影处不要全黑，这样更加真实)后，记录颜色传递给片元着色器
               //
               v2fData.color =UNITY_LIGHTMODEL_AMBIENT.rgb +color;

               return v2fData;
            }

            fixed4 frag (v2f i) : SV_Target
            {
                return fixed4(i.color.rgb,1);
            }
            ENDCG
        }
    }
}
```

## 兰伯特光照模型-逐片元光照

```c#
Shader "Unlit/LambertPY"
{
    Properties
    {
        //材质的颜色
       _MainColor("MainColor",Color) = (1,1,1,1)
    }
    SubShader
    {
        //设置向前渲染模式ForwardBase，主要是用来处理不透明物体的光照渲染
        Tags { "LightMode"="ForwardBase" }
       

        Pass
        {
            CGPROGRAM
            #pragma vertex vert
            #pragma fragment frag
            //引用对应的内置文件，为了以后的内置变量、结构体使用
            #include "UnityCG.cginc"
            #include "Lighting.cginc"
            
            fixed4 _MainColor;

            struct v2f
            {
                //裁剪空间内的顶点坐标
                float4 pos:SV_POSITION;
                //世界空间下法线的方向
                float3 normal:NORMAL;
            };


            v2f vert (appdata_base v)
            {
                v2f o;
                o.pos = UnityObjectToClipPos(v.vertex);
                o.normal = UnityObjectToWorldNormal(v.normal);
                return o;
            }

            fixed4 frag (v2f i) : SV_Target
            {
                float3 lightDir = normalize(_WorldSpaceLightPos0.xyz);

                //对插值后的法线进行归一化,因为从顶点到片元着色器中间的插值计算部分，得到的法线结果可能并不是单位向量
                fixed3 nornor = normalize(i.normal);

                float3 color = _LightColor0.rgb*_MainColor.rgb*max(0,dot(nornor,lightDir));
                
                color = UNITY_LIGHTMODEL_AMBIENT.rgb + color;

                return fixed4(color.rgb,1);
            }
            ENDCG
        }
    }
}
```

## 半兰伯特光照模型

- 公式：漫反射光照颜色 = 光源的颜色 * 材质的漫反射颜色 *（（标准化后物体表面法线向量· 标准化后光源方向向量）* 0.5 + 0.5）

- 目的：让背光面可以有明暗变化

### 半兰伯特光照模型逐顶点光照和逐片元光照

## Phong式高光反射模型

- 公式：高光反射光照颜色 = 光源的颜色 * 材质高光反射颜色 * max（0, 标准化后观察方向向量· 标准化后的反射方向）幂

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250914150835132.png" alt="image-20250914150835132" style="zoom:50%;" />

- 以上公式中用到的关键信息

> 1.观察者的位置（摄像机的位置）
>   _WorldSpaceCameraPos
> 2.相对于法向量的反射向量 方法
>   reflect(入射向量,顶点法向量) 返回反射向量
> 3.指数幂 方法
>  pow(底数，指数) 返回计算结果

## Phong光照模型

- 相乘: 颜色相乘时，最终颜色会往黑色靠拢

  两个颜色混合时一般用颜色相乘
  因为真实世界中多个颜色混在一起最终会变成黑色

- 相加: 颜色相加时，最终颜色会往白色靠拢
  计算光照反射时一般用颜色相加，因为向白色靠拢能带来 更亮的感觉，复合光的表现

### Phong光照模型公式

- Phong光照模型公式：
  //物体表面光照颜色 = 环境光颜色 + 漫反射光颜色 + 高光反射光颜色
  //其中：
  //环境光颜色 = UNITY_LIGHTMODEL_AMBIENT(unity_AmbientSky、unity_AmbientEquator、unity_AmbientGround)
  //漫反射光颜色 = 兰伯特光照模型 计算得到的颜色
   //高光反射光颜色 = Phong式高光反射光照模型 计算得到的颜色

注意：
        //unity_AmbientSky、unity_AmbientEquator、unity_AmbientGround，这些内置变量都包含在 UnityShaderVariables.cginc 中

## Blinn-Phong光照模型

### Blinn-Phong高光反射光照模型

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250917152138946.png" alt="image-20250917152138946" style="zoom:50%;" />



- 为什么说Binn-Phong时Phong的改进呢？

  > 因为反射向量没有半角向量好算

- 公式：高光反射光照颜色 = 光源的颜色 * 材质高光反射颜色 * max（0, 标准化后顶点法线方向向量 · 标准化后半角向量方向向量）幂。

- 为什么要使用该公式呢？

  > 因为当视角方向与反射光方向夹角越小，高光强度越高，当里两方向相同时，半角向量不就正好等于法线，此时半角向量与法线向量的夹角最小，高光最强

  半角向量为视角方向和灯光方向的角平分线方向，即半角向量方向向量 = 视角单位向量 + 入射光单位向量

- Phong和Blinn-Phong的区别

> //由于两个光照模型中高光反射光照模型的计算方式不一样
> //从而会带来一些表现上的不同
> //1.高光散射
> //  Blinn-Phong模型的高光通常会产生相对均匀的高光散射，这会使物体看起来光滑而均匀。
> //  Phong模型的高光可能会呈现更为锐利的高光散射，因为它基于观察者和光源之间的夹角。
> //  这可能导致一些区域看起来特别亮，而另一些区域则非常暗。
> //2.高光锐度
> //  Blinn-Phong模型的高光通常具有较广的散射角，因此看起来不那么锐利。
> //  Phong模型的高光可能会更加锐利，特别是在观察者和光源夹角较小时，可能表现为小而亮的点。
> //3.光滑度和表面纹理
> //  Blinn-Phong模型通常更适合表现光滑的表面，因为它考虑了表面微观凹凸之间的相互作用，使得光照在表面上更加均匀分布。
> //  Phong模型有时更适合表现具有粗糙表面纹理的物体，因为它的高光散射可能会使纹理和细节更加突出。
>
> //4.镜面高光大小
> //  Blinn-Phong模型通常产生的镜面高光相对较大，但均匀分布。
> //  Phong模型可能会产生较小且锐利的镜面高光。

注：==_WorldSpaceLightPos0.xyz与`UnityWorldSpaceLightDir(worldPos)的区别==

1. 对于**平行光（Directional Light）**

- **结果相同**
  平行光没有 “位置” 概念（视为无限远），光线方向是平行的。

  - `_WorldSpaceLightPos0.xyz`：存储的是平行光的**世界空间方向**（已归一化）。
  - `UnityWorldSpaceLightDir(worldPos)`：函数内部会直接返回平行光的方向（与`worldPos`无关，因为光线平行）。

  因此，两者归一化后结果完全一致。

2. 对于**点光源（Point Light）或聚光灯（Spot Light）**

- 结果不同

  点光源 / 聚光灯有明确位置，光线从光源位置向四周发射。

  - `_WorldSpaceLightPos0.xyz`：存储的是光源的**世界空间位置**（不是方向）。直接归一化后得到的是 “从原点指向光源位置的方向”，这通常没有意义。
  - `UnityWorldSpaceLightDir(worldPos)`：函数会计算 “从`worldPos`指向光源位置的方向”（即光线的入射方向），这才是正确的光照方向。

# 九、纹理

## 1、单张纹理颜色采样

- 在shader中设置好对应的纹理属性后，通过公式：纹理坐标.xy * 纹理名_ST.xy + 纹理名_ST.wz或者直接用内置宏
  TRANSFORM_TEX(纹理坐标变量, 纹理变量)

```C#
Shader "Unlit/Lesson48"
{
    Properties
    {
        _MainTex("MainTex", 2D) = ""{}
    }
    SubShader
    {
        Pass
        {
            CGPROGRAM
            #pragma vertex vert
            #pragma fragment frag
            #include "UnityCG.cginc"

            //映射对应纹理属性的图片颜色相关数据
            sampler2D _MainTex;
            //映射纹理属性的缩放平移数据, 固定命名方式 纹理名_ST
            //  CG中映射ShaderLab中的纹理属性，需要有两个成员变量
            //一个用于映射纹理颜色数据，一个用于映射纹理缩放平移数据
            //_MainTex_ST.xy表示缩放，_MainTex_ST.zw表示平移
            float4 _MainTex_ST;

            v2f_img vert (appdata_base v)
            {
               v2f_img data;
               data.pos = UnityObjectToClipPos(v.vertex);

               //v.texcoord.xy//代表UV坐标
               //v.texcoord.zw//代表一些额外信息
               data.uv = v.texcoord.xy*_MainTex_ST.xy+_MainTex_ST.zw;
               return data;
            }

            fixed4 frag (v2f_img i) : SV_Target
            {
                fixed4 color = tex2D(_MainTex , i.uv);
                return color;
            }
            ENDCG
        }
    }
}
```

- 纹理相关设置
  - 2.Wrap Mode(循环模式)
    决定了缩放偏移的表现效果
    Repeat：在区块中重复纹理
    Clamp： 拉伸纹理的边缘
    Mirror：在每个整数边界上镜像纹理以创建重复图案
    Mirror Once：镜像纹理一次，然后将拉伸边缘纹理
    Per-axis：单独控制如何在U轴和V轴上包裹纹理
  - 3.Filter Mode(过滤模式)
    决定了放大缩小纹理时看到的图片质量
    Point：纹理在靠近时变为块状
    Bilinear：纹理在靠近时变得模糊
    Trilinear：与Bilinear类似，但纹理也在不同的Mip级别之间模糊
    过滤模式在开启MipMaps根据实际表现选择，可以达到不同的表现效果

## 2、单张纹理颜色结合Blinn-Phong光照模型

- 在计算纹理与光照相结合的shader时，有以下的3点注意点
  1.纹理颜色需要和漫反射颜色 进行乘法叠加, 它们两共同影响最终的颜色
  2.兰伯特光照模型计算时，漫反射材质颜色使用 1 中的叠加颜色计算
  3.最终使用的环境光叠加时，环境光变量UNITY_LIGHTMODEL_AMBIENT需要和 1 中颜色进行乘法叠加
  为了避免最终的渲染效果偏灰

  其他的计算步骤同BlinnPhong的逐片元光照实现，示例如下：
  
  ```C#
  fixed4 frag (v2f i) : SV_Target
  {
      //1.纹理颜色需要和漫反射材质颜色 进行乘法叠加, 它们两共同影响最终的颜色
      fixed3 albedo = _MainColor * tex2D(_MainTex,i.uv);
      //顶点指向光的方向
      float3 lightDir = normalize(UnityWorldSpaceLightDir(i.wpos));
      //2.兰伯特光照模型计算时，漫反射材质颜色使用 1 中的叠加颜色计算
      fixed3 Lambertcolor = albedo.rgb * _LightColor0.rgb * max(0,dot(lightDir,i.wnormal));
  
      float3 viewDir = normalize(UnityWorldSpaceLightDir(i.wpos));
      float3 halfDir =  normalize(viewDir+lightDir);
      //高光反射光
      fixed3 Specularcolor = _MainColor.rgb * _SpecularColor.rgb * pow(max(0,dot(halfDir,i.wnormal)),_SpecularNum);
      //3.最终使用的环境光叠加时，环境光变量UNITY_LIGHTMODEL_AMBIENT需要和 1 中颜色进行乘法叠加,为了避免最终的渲染效果偏灰
      fixed3 color = UNITY_LIGHTMODEL_AMBIENT.rgb * albedo +Lambertcolor+Specularcolor;
      return fixed4(color.rgb,1);
  }
  ```
  
  

## 3、凹凸纹理

有的物体并不凹凸，但可以通过纹理来塑造一个凹凸感，方式就是改变物体表面正常的法线信息，通过光照的明暗来创造一个视觉上的凹凸感

### 基于模型空间下的“假”法线纹理信息存储

- 使用图片像素来存储法线信息，则图片的像素rgb值就分别代表法线的xyz值，但需要进行一个映射计算

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250918195856040.png" alt="image-20250918195856040" style="zoom: 33%;" />

### 基于切线空间下的“假”法线纹理信息存储

- 什么是切线空间？
  每个顶点都有自己的切线空间，切线空间的z轴就是该顶点的法线方向，x轴为切线方向，y轴为xz的叉乘结果

> 因此真凹凸的地方在切线空间下的法线方向都是（0，0，1），映射为像素后就是（0.5，0.5，1），表现为浅蓝色，
>
> 假凹凸的部分才会有一些颜色上的区别。

## 4、实现法线纹理的凹凸效果

### 1) 切线空间下实现

```c#
Properties
{
    _MainColor("MainColor",Color) = (1,1,1,1)
    //单张纹理
    _MainTex ("MainTex", 2D) = "" {}
    //法线纹理
    _BumpMap("BumpMap",2D) = ""{}
    //凹凸程度
    _BumpScale("BumpScale",Range(0,1)) = 1
    _SpecularColor("SpecularColor",Color) = (1,1,1,1)
    _SpecularNum("SpecularNum",Range(0,20)) = 15

}
SubShader
{
    Tags { "LightMode"="ForwardBase" }
    Pass
    {
        CGPROGRAM
        #pragma vertex vert
        #pragma fragment frag

        #include "UnityCG.cginc"
        #include "Lighting.cginc"

        fixed4 _MainColor;
        sampler2D _MainTex; //颜色纹理
        float4 _MainTex_ST; //颜色纹理的缩放和平移
        sampler2D _BumpMap;
        float4 _BumpMap_ST;
        fixed _BumpScale;   //凹凸程度
        fixed4 _SpecularColor;
        fixed _SpecularNum;

        struct v2f
        {
            //裁剪空间下的顶点坐标
            float4 pos:SV_POSITION;

            float4 uv:TEXCOORD0; //xy为颜色纹理坐标，zw为法线纹理坐标
            //光的方向，相对于切线空间下的
            float3 lightDir:TEXCOORD1;  //TEXCOORDn 是通用插值寄存器,它不一定非得放纹理坐标，我也可以塞自定义数据
            //视角方向，相对于切线空间下的
            float3 viewDir:TEXCOORD2;
        };


        v2f vert (appdata_full v)
        {
            v2f o;
            //顶点，模型空间转裁剪空间
            o.pos = UnityObjectToClipPos(v.vertex);
            o.uv.xy = TRANSFORM_TEX(v.texcoord, _MainTex);
            o.uv.zw = TRANSFORM_TEX(v.texcoord, _BumpMap);
            
            //在顶点着色器当中，得到模型空间到切线空间的转换矩阵
            //计算副切线，通过切线与法线叉乘后再乘以切线中的w，就可以确定是哪一条
            float3 binormal = cross(normalize(v.tangent),normalize(v.normal)) *v.tangent.w; 
            binormal = normalize(binormal);
            //模型空间到切线空间的转换矩阵
            float3x3 rotation = float3x3(v.tangent.xyz,
                                         binormal,
                                         v.normal);

            //模型空间下光的方向
            o.lightDir = ObjSpaceLightDir(v.vertex);
            //乘以转换矩阵，可以得到切线空间下的光的方向
            o.lightDir = mul(rotation,o.lightDir);
            //模型空间下视角的方向
            o.viewDir = ObjSpaceViewDir(v.vertex);
            //同上
            o.viewDir = mul(rotation,o.viewDir);
            return o;
        }

        fixed4 frag (v2f i) : SV_Target
        {
            //归一化切线空间下的光和视角方向
            float3 norlightDir = normalize(i.lightDir);
            float3 norviewDir = normalize(i.viewDir);
            //取出法线纹理中的坐标对应的像素信息
            float4 packednormal = tex2D(_BumpMap,i.uv.zw);
            //转换后的切线空间下的法线(进行逆运算，可能包含解压运算)
            float3 tangentNormal = UnpackNormal(packednormal);
            //乘以凹凸程度，之后不可以再归一化
            tangentNormal *=_BumpScale;
            //颜色纹理和漫反射颜色的叠加
            fixed3 albedo = tex2D(_MainTex,i.uv.xy)* _MainColor.rgb;
            //兰伯特光
            fixed3 LambertCor = albedo * _LightColor0.rgb * max(0,dot(tangentNormal,norlightDir));
            //半角方向
            float3 halfDir = normalize(norlightDir+norviewDir);
            //Blinn_Phong
            fixed3  Specularcolor = _MainColor.rgb * _SpecularColor.rgb * pow(max(0,dot(halfDir,tangentNormal)),_SpecularNum);
            //
            fixed3 color= UNITY_LIGHTMODEL_AMBIENT.rgb * albedo+LambertCor+Specularcolor;
            return fixed4(color.rgb,1);
        }
        ENDCG
    }
}
```

### 2) 世界空间下实现

```c#
Shader "Unlit/Lesson52"
{
    Properties
    {
        _MainColor("MainColor",Color) = (1,1,1,1)
        //单张纹理
        _MainTex ("MainTex", 2D) = "" {}
        //法线纹理
        _BumpMap("BumpMap",2D) = ""{}
        //凹凸程度
        _BumpScale("BumpScale",Range(0,1)) = 1
        _SpecularColor("SpecularColor",Color) = (1,1,1,1)
        _SpecularNum("SpecularNum",Range(0,20)) = 15
    }
    SubShader
    {
        Tags { "LightMode"="ForwardBase" }

        Pass
        {
            CGPROGRAM
            #pragma vertex vert
            #pragma fragment frag


            #include "UnityCG.cginc"
            #include "Lighting.cginc"

            fixed4 _MainColor;
            sampler2D _MainTex; //颜色纹理
            float4 _MainTex_ST; //颜色纹理的缩放和平移
            sampler2D _BumpMap;
            float4 _BumpMap_ST;
            fixed _BumpScale;   //凹凸程度
            fixed4 _SpecularColor;
            fixed _SpecularNum;

            struct v2f
            {
                //裁剪空间下的顶点坐标
                float4 pos:SV_POSITION;
                float4 uv:TEXCOORD0; //xy为颜色纹理坐标，zw为法线纹理坐标
                //世界坐标系下的顶点坐标
                float3 worldPos:TEXCOORD1;
                //切线空间到世界空间的转换矩阵
                float3x3 rotation:TEXCOORD2;
            };

            v2f vert (appdata_full v)
            {
                v2f o;
                o.pos = UnityObjectToClipPos(v.vertex);
                o.uv.xy = TRANSFORM_TEX(v.texcoord, _MainTex);
                o.uv.zw = TRANSFORM_TEX(v.texcoord, _BumpMap);
                o.worldPos = mul(unity_ObjectToWorld,v.vertex);
                float3 wnormal = UnityObjectToWorldNormal(v.normal);
                float3 wTangent = UnityObjectToWorldDir(v.tangent);
                //世界坐标系下的副切线，必须是cross(切线，法线)，切线在前
                float3 wbinormal = cross(normalize(wTangent),normalize(wnormal))*v.tangent.w;
                wbinormal = normalize(wbinormal);
                ////切线空间到世界空间的转换矩阵
                o.rotation = float3x3(wTangent.x,wbinormal.x,wnormal.x,
                                      wTangent.y,wbinormal.y,wnormal.y,
                                      wTangent.z,wbinormal.z,wnormal.z);
               
                return o;
            }

            fixed4 frag (v2f i) : SV_Target
            {
                //世界空间下光的方向
                fixed3 lightDir = UnityWorldSpaceLightDir(i.worldPos);
                lightDir=normalize(lightDir);
                //世界空间下视角方向
                fixed3 viewDir= normalize(UnityWorldSpaceViewDir(i.worldPos));
                //先取出法线纹理中的像素信息通过法线纹理得出，切线空间下的法线
                float4 packedNormal = tex2D(_BumpMap,i.uv.zw);
                float3 TNormal = UnpackNormal(packedNormal);
                TNormal *=_BumpScale;
                //将从法线纹理得到的切线空间下的法线转换到世界坐标中
                float3 WNormal =  mul(i.rotation,TNormal);

                //颜色纹理和漫反射颜色的叠加
                fixed3 albedo = tex2D(_MainTex,i.uv.xy)* _MainColor.rgb;
                //兰伯特光照
                fixed3 LamCor = albedo.rgb* _LightColor0.rgb*max(0,dot(WNormal,lightDir));
                //Blinn_Phong高光反射
                float3 halfDir = normalize(lightDir+viewDir);
                fixed3 BlinnCor = _MainColor.rgb * _LightColor0.rgb*pow(max(0,dot(WNormal,halfDir)),_SpecularNum);
                fixed3 color = UNITY_LIGHTMODEL_AMBIENT.rgb*albedo +LamCor +BlinnCor;
                return fixed4(color.rgb,1);
                }
            ENDCG
        }
    }
}
```

### 3) 让凹凸系数不影响光的强弱效果

- 以上的两种实现方式都会出现调节凹凸系数而影响光的强弱的情况，有一种专门的算法

```C#
//TNormal *=_BumpScale;
//升级，凹凸程度不影响光照强度
TNormal.xy *=_BumpScale;
TNormal.z = sqrt(1.0 - saturate(dot(TNormal.xy, TNormal.xy)));
```

### 4）性能优化

```C#
struct v2f
{
    //裁剪空间下的顶点坐标
    float4 pos:SV_POSITION;
    float4 uv:TEXCOORD0; //xy为颜色纹理坐标，zw为法线纹理坐标
    //世界坐标系下的顶点坐标
    //float3 worldPos:TEXCOORD1;
    //切线空间到世界空间的转换矩阵
    //float3x3 rotation:TEXCOORD2;
    
    //性能升级版，因为float4计算速度更快
    //使用以下三个向量的xyz来存转换矩阵，w来存世界坐标系下的顶点坐标
    float4 TtoW0:TEXCOORD1;
    float4 TtoW1:TEXCOORD2;
    float4 TtoW2:TEXCOORD3;
};

v2f vert (appdata_full v)
{
    v2f o;
    o.pos = UnityObjectToClipPos(v.vertex);
    o.uv.xy = TRANSFORM_TEX(v.texcoord, _MainTex);
    o.uv.zw = TRANSFORM_TEX(v.texcoord, _BumpMap);
    //o.worldPos = mul(unity_ObjectToWorld,v.vertex);
    float3 worldPos = mul(unity_ObjectToWorld,v.vertex);
    float3 wnormal = UnityObjectToWorldNormal(v.normal);
    float3 wTangent = UnityObjectToWorldDir(v.tangent);
    //世界坐标系下的副切线，必须是cross(切线，法线)，切线在前
    float3 wbinormal = cross(normalize(wTangent),normalize(wnormal))*v.tangent.w;
    wbinormal = normalize(wbinormal);
    ////切线空间到世界空间的转换矩阵
    //o.rotation = float3x3(wTangent.x,wbinormal.x,wnormal.x,
    //                      wTangent.y,wbinormal.y,wnormal.y,
    //                      wTangent.z,wbinormal.z,wnormal.z);
    o.TtoW0 = float4(wTangent.x,wbinormal.x,wnormal.x,worldPos.x);
    o.TtoW1 = float4(wTangent.y,wbinormal.y,wnormal.y,worldPos.y);
    o.TtoW2 = float4(wTangent.z,wbinormal.z,wnormal.z,worldPos.z);
    
    return o;
}
```

## 5、渐变纹理

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250924175449364.png" alt="image-20250924175449364" style="zoom: 50%;" />

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250924180144204.png" alt="image-20250924180144204" style="zoom:50%;" />

### 计算公式及示例

​        //  （（标准化后物体表面法线向量· 标准化后光源方向向量）* 0.5 + 0.5）
​        //   利用上值从渐变纹理中取出对应颜色，参与漫反射光照计算 得出漫反射颜色
​        //      diffuseColor = 光源的颜色 * 材质的漫反射颜色 * 渐变纹理中取出的颜色
​        //  4-4 计算Blinn Phong光照模型，其中的漫反射光照颜色使用上一步计算出来的颜色

```C#
struct v2f
{
    float4 pos:SV_POSITION;
    float3 WPos:TEXCOORD0;
    float3 WNormal:TEXCOORD1;
};


v2f vert (appdata_base v)
{
    v2f o;
    o.pos = UnityObjectToClipPos(v.vertex);
    o.WPos = mul(unity_ObjectToWorld,v.vertex);
    o.WNormal = UnityObjectToWorldNormal(v.normal);
    
    return o;
}

fixed4 frag (v2f i) : SV_Target
{
    float3 lightDir = normalize(_WorldSpaceLightPos0.xyz);
    //
    fixed Lamuv = dot(normalize(i.WNormal),lightDir)*0.5+0.5;
    //计算出纹理颜色
    fixed3 TexColor = tex2D(_RampTex,fixed2(Lamuv,Lamuv));
    fixed3 Lamcolor = _MainColor.rgb * _LightColor0.rgb * TexColor;

    float3 viewDir = normalize(_WorldSpaceCameraPos.xyz-i.WPos);
    float3 halfDir = normalize(viewDir + lightDir);
    fixed3 specolor = _LightColor0.rgb * _SpecularColor.rgb * pow(max(0,dot(halfDir,i.WNormal)),_SpecularNum);

    fixed3 Color = UNITY_LIGHTMODEL_AMBIENT.rgb + Lamcolor + specolor;
    return fixed4(Color.rgb,1);
}
```

- 修改渐变纹理设置 避免黑点出现

  //避免渐变纹理接缝处有黑点
  //我们需要将纹理的Wrap Mode(循环模式)切换为 Clamp(拉伸模式)

   //出现黑点的原因是：
  //浮点数计算可能存在误差，会出现超过1的值（1.00001）
  //如果使用Repeat(重复模式)，会舍弃整数部分，保留小数0.00001
  //这时对应的颜色会是最左边的值，因此会出现黑色

## 6、遮罩纹理

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250925203154238.png" alt="image-20250925203154238" style="zoom: 33%;" />

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250925204011576.png" alt="image-20250925204011576" style="zoom: 33%;" />



# 十、透明

## 1、透明必备知识

- 渲染顺序基础知识：

  > 几何体（渲染队列为几何队列）会先渲染，深度已经写入缓冲区。
  >
  > 半透明物体（渲染队列为透明队列）会后渲染，并且会从远到近的渲染

- 深度测试和深度写入带来的好处：

  > 我们不需要关心不透明物体的渲染顺序，因为即使先渲染最前方的物体，后方物体也会因为不通过深度测试而呈现出正确的效果。

- 关闭半透明物体的深度写入后：

  > 需要正确的渲染顺序才可以出现正确的效果。

  - 半透明物体应该打开混合，混合也就是当半透明物体通过深度测试后，会将自身颜色与颜色缓冲区的颜色进行混合

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250926164356162.png" alt="image-20250926164356162" style="zoom: 80%;" />

但是排序是基于物体的，而不是片元的，以下是解决方案

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250926164959078.png" alt="image-20250926164959078" style="zoom: 80%;" />

## 2、混合颜色的计算a

- 混合颜色的计算公式

![image-20250926173019021](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250926173019021.png)

- 代码该怎么表示

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250926173346007.png" alt="image-20250926173346007" style="zoom:80%;" />

- 混合因子是什么？该用什么？

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250926173551663.png" alt="image-20250926173551663" style="zoom:80%;" />

- Unity已经提供了一些现成的混合操作，使用 Blend 混合操作；来使用，如BlendOp Add；

![image-20250926173908103](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250926173908103.png)

- 常见的混合类型

![image-20250926201020406](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250926201020406.png)

## 3、透明度测试

透明度测试（Alpha Test）是一种通过让像素要么完全透明（不显示）、要么完全不透明（显示）的渲染方式（没有半透明过渡）。它通过判断像素的 Alpha 值是否满足某个阈值（例如 `alpha > 0.5`）来决定是否保留该像素，不满足条件的像素会被直接丢弃。

- 实际开发中的使用示例：

> **植物叶片**：叶片边缘通常是不规则的（如草、树叶），但中间部分完全不透明，用透明度测试可以精准显示叶片形状，避免半透明混合带来的边缘模糊。
>
> **镂空纹理**：如栅栏、网格、布料上的网眼等，这些纹理有清晰的 “孔洞”，需要严格区分 “显示” 和 “不显示” 的区域。
>
> **图标或 UI 元素**：某些图标有尖锐的透明边缘（如文字、符号），用透明度测试可以避免半透明导致的边缘抗锯齿异常。

```c#
//取颜色纹理的颜色
fixed4 TexCor = tex2D(_MainTex,i.uv);
//判断是否保留的语句
if(TexCor.a<_Cutoff)
    discard;
```

## 4、正常透明度混合与开启深度写入的半透明效果

### 正常透明混合

正常高光Blinn-phong高光反射下的半透明效果如下图所示：

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251011212602634.png" alt="image-20251011212602634" style="zoom:67%;" />

此时的深度写如是关闭的，且Tags如下：

```c#
Tags{"Queue"="Transparent" "IgnoreProjector"="True" "RenderType"="Transparent"}


//关闭深度写入
ZWrite Off
//将颜色混合设置为半透明效果(正常)
Blend SrcAlpha OneMinusSrcAlpha
```

但是这种半透明效果在面对复杂模型时会渲染错误，如下图所示：

![image-20251011152535043](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251011152535043.png)

因此需要使用以下方式

### 开启深度写入的半透明效果

- 开启深度写入的半透明效果的基本原理

> 基本原理：
> 使用两个Pass渲染通道来处理渲染逻辑
> 第一个Pass：开启深度写入，不输出颜色
> 		目的是让该模型各片元的深度值能写入深度缓冲
> 第二个Pass：进行正常的透明度混合（和上节课一样）

这样做的话，当执行第一个Pass时，会执行深度测试，并进行深度写入

如果此时该片元没有通过深度测试会直接丢弃，不会再执行第二个Pass
对于同一个模型中处于屏幕同一位置的片元们，会进行该位置的深度测试再决定渲染哪个片元

- 如何做到不输出颜色？
  //  使用 ColorMask 颜色遮罩 渲染状态(命令)
  //  它主要用于控制颜色分量是否写入到颜色缓冲区中
  //  ColorMask RGBA 表示写入颜色的RGBA通道
  //  ColorMask 0    表示不写入颜色
  //  ColorMask RB   表示只写入红色和蓝色通道

==注意==：
1.开启深度写入的半透明效果，模型内部之间不会有任何半透明效果（因为模型内部深度较大的片元会被丢弃掉）
2.由于有两个Pass渲染通道，因此它会带来一定的性能开销

- 如何实现开启深度写入的半透明效果
  1.我们复制 Lesson57 中透明度混合的Shader代码
  2.在SubShader中之前的Pass渲染通道前面加一个Pass渲染通道
  3.在新加Pass渲染通道中开启深度写入，并且使用 ColorMask 0 颜色遮罩 渲染命令，不输出颜色

```c#
pass
{
    ZWrite On
    ColorMask 0
}
```

- 缺点：模型自身的不会进行半透明混合颜色输出，但已经满足基本开发

![image-20251011214355307](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251011214355307.png)



## 5、双面渲染的透明效果

- 双面渲染的透明效果的基本原理

  >  默认情况下，Unity会自动剔除物体的背面，而只渲染物体的正面
  > 双面渲染的基本原理就是利用我们之前学习过的 Cull 剔除指令来进行指定操作
  > Cull Back     背面剔除
  > Cull Front    正面剔除
  > Cull Off      不剔除
  > 不设置的话，默认为背面剔除

对于透明度测试Shader
由于它无需混合，因此我们直接 关闭剔除即可

对于透明度混合Shader
由于它需要进行混合
需要使用两个Pass，一个用于渲染背面，一个用于渲染正面
两个Pass中除了剔除命令不同 其他代码和之前一致

- 具体实现方式

# 展示：

屏幕后处理烟雾、
