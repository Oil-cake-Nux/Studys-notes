

# 一、API脚本查询

> - 直接搜索unityAPI，可以搜索框内搜索关键词
>
> - 右上角手册部分可以查询某模块功能

# 二、API

#### 一、打印函数

> - print与Debug.log具有相同的功能
> - 使用print方法必须让当前类继承自MonoBehaviour类

```c#
print("第一节课");
Debug.Log("UnityAPI");
```

#### 二、人为输出警告、错误

```c#
Debug.LogWarning("这是一个警告")；
Debug.LogError("这是一个错误")；
```

#### 三、reset函数

> - **调用时间**：当第一次把脚本挂载到对象身上或主动使用reset命令时。
> - **功能**：将脚本里数据恢复为默认值

```c#
public int Attackalue = 10;
private void Reset()
{
    Debug.Log("调用reset");
}
```

#### 四、Awake函数

> - **调用时间**：
>
> 1.在游戏运行中，物体由未激活状态变为激活状态调用一次（即使Script未激活），后续未激活状态变为激活状态也不会调用。
>
> 2.Unity调用每个物体的Awake顺序是不一定的，需要人为 干预。
>
> 3.游戏运行开始调用一次。
>
> - 作用：1、加载UI所用资源
>
> 2.Unity中使用Awake对物体进行初始化，不使用构造函数。

```c#
private void Awake()
{
    Debug.Log("调用Awake");
}
```

#### 五、OnEnable函数与OnDisable

> - **OnEnable调用时间**：
>
> 1.运行开始调用一次，且之后的每一次未激活状态变为激活状态(物体或者Script组件都可以)都会调用一次。
>
> - **OnDisable调用时间**
>
> 与OnEnable相反
>
> - 使用举例：每次怪物死亡复活后血量变为100，如下所示。

```c#
private float Hp=1;
private void OnEnable()
{
    Hp=100；
    Debug.Log("调用OnEnable");
}
```

#### 六、Start方法

> - **调用时间**：与Awake相似，且后于Awake执行，前于Updata第一帧执行。
> - 与Awake相似

#### 七、使用外部赋值来计划赋值顺序

> - **外部赋值**：首先需要声明，然后可以进行赋值

```c#
 public No2_EventFunction api;//声明No2_EventFunction变量，No2_EventFunction为Scrip文件名称
//然后在函数内对No2_EventFunction内的变量进行赋值
void Start()
{
    api.attackValue = 100;
}
```

- ==变量声明时赋值>Unity检视面板赋值>Awake>onEnable>start>外部赋值==

#### 八、LateUpdate

> - **调用时间**：每次Update调用后调用
> - **使用示例**：摄像头跟随角色移动

#### 九、OnApplicationQuit

> - **调用时间**：
>
> 1、在用户终止播放时调用
>
> 2、程序退出之前所有游戏对象都会调用
>
> 3、网页视图关闭时调用
>
> - **作用**：用于处理游戏退出后的逻辑

#### 十、OnDestroy

> - **调用时间**：
>
> 1、场景或游戏结束
>
> 2、当前脚本或该脚本所挂载的游戏物体被移除
>
> 3、网页视图关闭时调用
>
> - **作用**：用于一些游戏物体的摧毁

#### 十一、FixUpdate

- 作用：主要用于物理更新，每固定帧执行一次，可以设置FixUpdate更新的时间

> Edit–>Project Settings–>Time–>Fixed TimeStep(帧间隔时间)

- Update类型的函数执行顺序

> Update()->FixedUpdate()–>LateUpdate()

# 三、使用代码

#### 一、创造一个空的游戏物体

> - **代码示例**：

```c#
GameObject myGo = new GameObject("Mygameobject");
```

#### 二、复制出一个已有的物体（Instantiate）

> - **示例代码**：

```c#
//创建一个与预制体相同的物体
GameObject bullet = Instantiate(bulletPrefab,QiangGuan.position,this.transform.rotation);
//复制一个物体
GameObject.Instantiate(grisGo);
```

#### 三、创建基本的游戏物体类型（原始几何体）

> - **示例代码**：

```c#
GameObject.CreatePrimitive(PrimitiveType.Plane);//创建一个平面体
```

#### 四、游戏物体的激活与失活

> - **示例代码**：

```c#
gameObject.SetActive(false);//使当前游戏物体失活
gameObject.SetActive(true);//使当前游戏物体激活
```

> - 当在该Script组件中添加游戏物体grisGo，并使grisGo=Gris时，当使grisGo失活，也就是Gris失活

```C#
public GameObject grisGo; 
void Start()
{
    grisGo.SetActive(false);
}
```

![image-20241025204357490](unityAPI.assets/image-20241025204357490.png)

#### 五、游戏物体的销毁

- Destroy不仅可以删除对象，还可以删除脚本。不是立即删除，下一帧把对象从内存中移除
- DestroyImmediate方法会立即删除对象。一般使用Destroy方法。

```c#
//延迟五秒删除Test2对象
GameObject.Destroy(Test2,5);
```



#### 六、通过本组件输出被挂载物体的层级和标签

```C#
Debug.Log("当前脚本挂载的对象是"+gameObject.name); //物体名称
Debug.Log("当前脚本挂载的对象是"+gameObject.tag); //物体标签
Debug.Log("当前脚本挂载的对象是"+gameObject.layer); //物体层级
Debug.Log("当前脚本挂载的对象是"+gameObject.activeInHierarchy); //物体失活、激活状态
Debug.Log("当前脚本挂载的对象是"+gameObject.activeSelf); //物体失活、激活状态同上
```

#### 7、过场景不移除

- 作用：切换场景时，场景中的对象都会被自动删除掉，使用以下方法可以保证过场景不被移除。

```C#
//一般传自己所挂载的游戏物体
GameObject.DontDestroyOnLoad(this.gameObject);
```



# 四、在本物体代码组件中对其他物体进行操作

#### 一、已经在本物体中引用其他物体（）

> - 可以使用引用时所使用的物体名实现操作，如以上图中可进行以下操作

``` c#
grisGo.tag
```

#### 二、未引用其他物体

> - 通过找寻游戏物体名来实现操作，但不会在UNITY的Inspector中显示Camera物体

```c#
GameObject Camera = GameObject.Find("Main Camera");
Debug.Log(Camera.activeSelf);
```

- ==通过以下操作可在Script中组件中创建游戏物体，并进行关联,效果如图所示==

```c#
public GameObject Enemygos;
void Start()
{    
    Enemygos = GameObject.Find("Enemies");
}
```

![image-20241122171504827](unityAPI.assets/image-20241122171504827.png)

> - 通过标签查找

```c#
//进行单个查找
GameObject Camera = GameObject.FindGameObjectWithTag("Maincamera");  
Debug.Log(Camera.activeSelf);
//进行多个查找
GameObject[] Enemys = GameObject.FindGameObjectsWithTag("Enemy");
for (int i = 0; i < Enemy.Length; i++)
{
    Debug.Log("敌人的名字为" + Enemys[i].name);
}
```

> - 通过类型查找

```c#
//通过类型查找单个游戏物体
No2_EventFunction No2_EventFunction = GameObject.FindObjectOfType<No2_EventFunction>();
Debug.Log(No2_EventFunction.name);
//通过类型查找多个游戏物体
BoxCollider[] Enemys = GameObject.FindObjectsOfType<BoxCollider>();//查找所以带有BoxCollider组件的物体
for (int i = 0; i < Enemys.Length; i++)
{
    Debug.Log("敌人的名字为" + Enemys[i].name);
}
```

# 五、MonoBehaviour基类

#### 1、Behaviour、MonoBehaviour、Component、Object的关系

> - MonoBehaviour继承自Behaviour类，Behaviour继承自Component类、Component继承自Object类

```c#
Debug.Log("当前组件激活状态为" + this.enabled);
Debug.Log("当前组件所挂载的对象名称为" + this.name);
Debug.Log("当前组件是否激活并使用Behaviour" + this.isActiveAndEnabled);
```

==注==：在获得游戏组件之前需先将该组件在unity添加到游戏物体上，而获取的目的是可以在代码中使用该组件。

##### 1、获取游戏物体组件（`GetComponent`）

```c#
No4_MonoBehaviour No4_MonoBehaviour=gameObject.GetComponent<No4_MonoBehaviour>();//获得
```

##### 2、获取游戏父/子物体组件(GetComponentInChildren/Parent)

```c#
Debug.Log(Enemygos.GetComponentInChildren<BoxCollider>());//获得单个子对象游戏物体组件，优先遍历自己
Debug.Log(Enemygos.GetComponentsInChildren<BoxCollider>());//获得多个子对象游戏物体组件，得到BoxCollider[]
Debug.Log(Enemygos.GetComponentInParent<BoxCollider>());//从父对象获得游戏物体组件
```

##### 3、通过组件查找组件

````c#
//通过组件查找
GameObject Grisgo = GameObject.Find("Gris");
SpriteRenderer sr=Grisgo.GetComponent<SpriteRenderer>();//sr为Grisgo的SpriteRenderer组件
Debug.Log(sr.GetComponent<Transform>());//最终会获得Grisgo的Transform组件
````

#### 2、为某游戏物体添加组件

```c#
Test2.AddComponent<Lesson2>();
this.AddComponent<Lesson2>(); 
```

# 六、Transform组件

#### 一、`Transform`组件的查找

```c#
public GameObject Grisgo;
void Start()
{
    Grisgo = GameObject.Find("Gris");
    Debug.Log(this.transform);
    Debug.Log(Grisgo.transform);
    Transform Gris_tf = Grisgo.transform;
    Debug.Log(Gris_tf.name);//查找出Gris_tf所挂载的游戏物体名称
    Debug.Log(Gris_tf.gameObject);
}
```

- 其中“Gris_tf.name”与“Gris_tf.gameObject”相似但不相同，不同效果如下图所示

![image-20241115201624853](unityAPI.assets/image-20241115201624853.png)

#### 二、`Transform`的全局与局部位置和旋转信息

- 要会区分世界坐标和本地坐标，世界方向和本地方向；
- 要区分Translate（），依旧自身和世界坐标的区别。

```c#
Debug.Log("Gris下子对象的个数是" + Gris_tf.childCount);

//世界坐标和世界角度
Debug.Log("Gris在世界坐标下的位置是" + Gris_tf.position);
Debug.Log("Gris以四元数表示的旋转是" + Gris_tf.rotation);
Debug.Log("Gris以欧拉角形式（度数形式）表示的旋转是" + Gris_tf.eulerAngles);

//局部坐标与局部角度
Debug.Log("Gris的相对于父亲的坐标为:" + Gris_tf.localPosition);
Debug.Log("Gris的相对于父亲的以四元数表示的旋转为:" + Gris_tf.localRotation);
Debug.Log("Gris的相对于父亲的欧拉角形式（度数形式）表示的旋转为:" + Gris_tf.localEulerAngles);
Debug.Log("相对于父亲的缩放" + Gris_tf.localScale);
Debug.Log("Gris的自身坐标的正前方(Z轴方向)：" + Gris_tf.forward);
Debug.Log("Gris的自身坐标的正右方(X轴方向)：" + Gris_tf.right);
Debug.Log("Gris的自身坐标的正上方(Y轴方向)：" + Gris_tf.up);
Debug.Log("当前组件所挂载的对象的名为Gris的子对象的Transform组件为：" + transform.Find("Gris"));
Debug.Log("当前组件所挂载的对象的第一个（0号索引）子对象的Transform组件为：" + transform.GetChild(0));
Debug.Log("Gris在其父对象的同级子对象中的索引号为：" + Gris_tf.GetSiblingIndex());

void Update()
{
    //以自身坐标系方向进行移动
    //Grisgo.transform.Translate(1, 1, 1);*///依据自身坐标系方向1，1,1的速度移动
    //Grisgo.transform.Translate(Vector2.left);
    //Grisgo.transform.Translate(Vector2.left * movespeed,Space.Self);//依据自身坐标系
    //Grisgo.transform.Translate(Grisgo.transform.right*movespeed,Space.World);//依据世界坐标系
    //以世界坐标系方向进行移动
    //Grisgo.transform.Translate(Vector2.left * movespeed, Space.World);
    //以自身坐标方向，v3为（0,0,1),因此是z轴朝向时，绕着Z轴顺时针旋转为其旋转方向
    Grisgo.transform.Rotate(v3);
}
```

#### 三、position的使用

- 注意区分Position和localPosition的区别
- Position不可以单独对xyz赋值，只能整体赋值（new Vector3（x，y，z））

#### 四、角度和旋转

- 1.rotation和eulerAngles的区别

- > 因此应该使用==*this.transform.localEulerAngles.x*==来获取本物体的旋转角度，且该角度一定不是负数（为0~360间的数）

```c#
print(this.transform.rotation);	//打印结果为四元数
print(this.transform.eulerAngles);	 //打印结果为角度
```

- 2.Transform面板下的rotation为相对父物体的旋转角度，因此eulerAngles——>世界坐标系下的rotation

localrotation——>面板下的rotation

- 3.旋转

```C#
//自传
//绕本地Z轴旋转
this.transform.Rotate(Vector3.up * Time.deltaTime*100);
//绕世界Z轴旋转
this.transform.Rotate(Vector3.up * Time.deltaTime*100,Space.World);

//相对与某点的某轴旋转
transform.RotateAround(Vector3.zero,Vector3.up,Time.deltaTime*100);
```

==注：移动和旋转函数Translate、Rotate，仅有一个参数时，该参数不要使用本地方向（如：Transform.up）。也不要使用本地方向+Space.Self的参数组合==

#### 五、看向

- 让一个对象看向一个点或者一个对象

```c#
//使该物体看向某点
this.transform.LookAt(Vector3.zero);
//使物体看向另一个物体，只需传入被看向物体的Transform
this.transform.LookAt(looked);
```

#### 六、父子关系

- 找儿子相关方法
- transform.Find()与Gameobject.Find()的区别是前者只能找儿子，后者全局都能找但消耗资源大

```c#
 //获取子对象(失活情况下也可以找到),但找不到自己的孙子
print(father.transform.Find("son"));
//获取众多儿子中的某一个
print(father.transform.GetChild(1));
```

- 儿子设置父亲的一些操作

```c#
//断绝父子关系
this.transform.parent = null;
//认爸爸
this.transform.parent = GameObject.Find("Father").transform;

//使用API来设置父子关系
this.transform.SetParent(null);
this.transform.SetParent(GameObject.Find("Father2").transform); 

//如果第二个参数为true，则在指定父对象后自身世界坐标位置和大小不会改变，如果是false，则面板坐标和缩放不会改变
this.transform.SetParent(GameObject.Find("Father2").transform，true); 

//判断是否为我的父亲

```

# 七、V2向量

- 向量可以直接进行加减

#### 一、`Vector2`类中的静态变量（实际为属性）

```c#
Debug.Log(Vector2.up);//y轴正方xiang
Debug.Log(transform.up);//三维向量y轴正方向
Debug.Log(Vector2.down);
Debug.Log(Vector2.left);
Debug.Log(Vector2.right);//x轴正方向
Debug.Log(Vector2.one);//单位向量
Debug.Log(Vector2.zero);//零向量
```

#### 二、`Vector2`类中的构造函数

```c#
Vector2 v2 = new Vector2(2, 2);
print(v2);
print("v2向量的模长为："+v2.magnitude);
print("v2向量的模长的平方为："+v2.sqrMagnitude);
print("v2向量单位化："+v2.normalized);
//v2=v2.normalized;
print("v2向量的XY值分别是："+v2.x+","+v2.y);
print("v2向量的XY值(使用索引器访问)分别是："+v2[0]+","+v2[1]);
bool v2e = v2.Equals(new Vector2(1, 1));
print(v2e);
v2.Normalize();//将v2变成单位向量
print("v2向量为：" + v2);
v2.Set(23, 4);//设置v2向量的值
transform.position = v2;  
```

#### 三、静态函数

```c#
Vector2 va=new Vector2(1,0);
Vector2 vb = new Vector2(0,1);
print("va、vb两向量间的无符号夹角为：" +Vector2.Angle(va,vb));
print("va、vb两点间的距离为：" +Vector2.Distance(va,vb));
print("va、vb中更大的x值和更大的y值来组成一个新的向量为：" + Vector2.Max(va, vb));
print("va、vb中更小的x值和更小的y值来组成一个新的向量为：" + Vector2.Min(va, vb));
print("取va、vb向量差值的0.5倍与va相加得来的新向量(线性差值)" + Vector2.Lerp(va, vb, 0.5f));//等于va+(vb-va)*t，t属于0-1
print("取va、vb向量差值的-1倍与va相加得来的新向量(线性差值)" + Vector2.LerpUnclamped(va, vb, -1));//等于va+(vb-va)*t，t属于整个实数域
print("将va以不超过0.5f的移动步频移向vb" + Vector2.MoveTowards(va, vb, 0.5f));
print("va到vb的有符号角度（以逆时针为正）为：" + Vector2.SignedAngle(va, vb));
print("va和vb在x、y方向上的分量相乘得到的新向量为：" + Vector2.Scale(va, vb));
```

#### 四、使物体自动向目标物体移动

```c#
//控制Gristf以先快后慢的速度向Tragettf移动
Gristf.position = Vector2.Lerp(Gristf.position, Tragettf.position, 0.01f);

//控制Gristf匀速向Tragettf移动
percent += lerpspeed*Time.deltaTime;	//以每秒为单位进行插值
Gristf.position = Vector2.Lerp(Gristf.position, Tragettf.position, percent);

//与上述方法效果相同
Gristf.position=Vector2.MoveTowards(Gristf.position,Tragettf.position,0.01f);

//Gristf平滑过度到目标位置
Vector2 currentvelocity = new Vector2(1, 0);
Gristf.position = Vector2.SmoothDamp(Gristf.position, Tragettf.position, ref currentvelocity, 1f);
```

# 八、坐标转换

- 世界坐标的点和方向与本地坐标的点和方向的相互转换
- 本地转世界更加常用

```c#
//本地坐标系的点 转换为世界坐标系的点(受缩放影响)
print("本地转世界 "+this.transform.TransformPoint(new Vector3(1,0,1)));
//本地坐标系的点 转换为世界坐标系的点(不受缩放影响)
print("本地转世界 " + this.transform.TransformDirection(new Vector3(1, 0, 1)));
//受缩放影响
print("本地转世界 " + this.transform.TransformVector(new Vector3(1, 0, 1)));


//将某点坐标以相对于某物体为中心的局部坐标形式输出(受缩放影响)
print(this.transform.InverseTransformPoint(new Vector3(1, 1, 1)));

//将某方向以相对于某物体为中心的本地坐标方向形式输出（有两种）
//不受缩放影响
print(this.transform.InverseTransformDirection(new Vector3(1, 1, 1)));
//受缩放影响
print(this.transform.InverseTransformVector(new Vector3(1, 1, 1)));
```



# 八、Input类

#### 一、水平轴、垂直轴的输入检测(`Input.GetAxis`和`Input.GetAxisRaw`)

```C#
 //连续检测（移动）
 //按下相应按键后快速的逐渐变化到1或-1
 Debug.Log("玩家输入的水平轴为：" + Input.GetAxis("Horizontal"));
 Debug.Log("玩家输入的垂直轴为：" + Input.GetAxis("Vertical"));
 //按下相应按键后瞬间变化为1或-1
 Debug.Log("玩家输入的边界水平轴为：" + Input.GetAxisRaw("Horizontal"));
 Debug.Log("玩家输入的边界垂直轴为：" + Input.GetAxisRaw("Vertical"));
 Debug.Log("玩家鼠标在X轴移动的变化量为：" + Input.GetAxis("Mouse X"));
 Debug.Log("玩家鼠标移动的Y轴的变化量为：" + Input.GetAxis("Mouse Y"));
```

#### 二、按键的连续、间隔检测

```c#
//事件的连续检测
if (Input.GetButton("Fire1"))
{
    Debug.Log("玩家正在攻击");
}

//事件的间隔检测（检测的是事件对应的某个键盘或鼠标按键）
if (Input.GetButtonDown("Jump"))
{
    Debug.Log("玩家按下跳跃键");
}
if (Input.GetButtonUp("Jump"))
{
    Debug.Log("玩家松开蹲下键");
}

//直接检测键盘上的某个按键
if(Input.GetKeyDown(KeyCode.Q))
{
    print("当前玩家按下了Q键");
}
if (Input.anyKeyDown)
{
    print("当前玩家按下了任意一个按键，游戏开始");
}

//检测鼠标按键
if (Input.GetMouseButton(0))
{
    print("玩家按住了鼠标左键");
}
if(Input.GetMouseButtonDown(1))
{
    print("玩家按下了鼠标右键");
}
if (Input.GetMouseButtonUp(2))
{
    print("玩家松开了鼠标中键");
}

//是否有键盘或鼠标的任意键长按
 if (Input.anyKey)
 {
     print("有键长按");
 }

 //是否有任意键按下
 if (Input.anyKeyDown)
 {
     print("有键按下");
     //这一帧的键盘输入是什么
     print(Input.inputString);
 }
```

#### 三、手柄、陀螺仪

```c#
//手柄相关
//得到连接的手柄的所有的按钮的名字
string[] str = Input.GetJoystickNames();
//某一个手柄键按下
if (Input.GetButtonDown("Jump"))
{
    Debug.Log("玩家按下跳跃键");
}
//某一个手柄键松开
if (Input.GetButtonUp("Jump"))
{
    Debug.Log("玩家松开跳跃键");
}
//长按某手柄键
if (Input.GetButton("Jump"))
{
    Debug.Log("玩家长按跳跃键");
}

//移动设备触摸相关
if (Input.touchCount > 0)
{
    //得到第一个触摸屏幕的点
    Touch th1 = Input.touches[0];

    //然后可以
    print(th1.position);
    print(th1.deltaPosition);
}
```

- 陀螺仪

```c#
//是否开启陀螺仪
Input.gyro.enabled = true;
//重力加速度向量
print(Input.gyro.gravity);

//旋转速度
print(Input.gyro.rotationRate);

//当前的旋转四元数
print(Input.gyro.attitude);
```

#### 四、手机触屏输入

```C++
// 1. 检测是否有触摸
if (Input.touchCount > 0) {
    // 有触摸输入
}

// 2. 获取触摸信息
Touch touch = Input.GetTouch(0); // 获取第一个触摸

// 3. 触摸阶段（非常重要！）
switch (touch.phase) {
    case TouchPhase.Began:      // 手指刚触摸屏幕
        Debug.Log("触摸开始");
        break;
    case TouchPhase.Moved:      // 手指在屏幕上移动
        Debug.Log("触摸移动");
        break;
    case TouchPhase.Stationary: // 手指按住屏幕不动
        Debug.Log("触摸静止");
        break;
    case TouchPhase.Ended:      // 手指离开屏幕（正常结束）
        Debug.Log("触摸结束");
        break;
    case TouchPhase.Canceled:   // 触摸被系统取消
        Debug.Log("触摸取消");
        break;
}

// 常用属性
Vector2 position = touch.position;        // 屏幕坐标位置
Vector2 deltaPosition = touch.deltaPosition;  // 自上一帧的位移
float deltaTime = touch.deltaTime;        // 自上一帧的时间
int fingerId = touch.fingerId;            // 手指ID（用于多点触控区分）
float pressure = touch.pressure;          // 压力值（支持3D Touch的设备）
int tapCount = touch.tapCount;            // 连击次数（双击、三击）

```



# 九、Screen相关

```c#
//当前屏幕分辨率
Resolution r = Screen.currentResolution;
print("当前屏幕分辨率的宽" + r.width + "高" + r.height);

//当前窗口的宽高，不是设备分辨率的宽高
//一般写代码要用窗口宽高做计算时就用他们
print(Screen.width);
print(Screen.height);

//屏幕休眠模式
Screen.sleepTimeout = SleepTimeout.NeverSleep; //永不息屏

//运行时是否全屏模式
Screen.fullScreen = true;
```



# 九、消息发送机制

#### 一、`SendMessage`函数

- 当执行以下代码时，会调用该物体上挂载的不同代码组件中所有的“`GetMsg`”函数。

```C#
gameObject.SendMessage("GetMsg");
```

- 执行一下代码会发送消息到自己和子对象或自己和父对象，即调用该对象里的“GetMsg”方法。

```c#
//广播消息，向下发，所有的子对象代码组件，包括自己
BroadcastMessage("GetMsg");
//广播消息，向上发，所有的父对象代码组件，包括自己
SendMessageUpwards("GetMsg");
```

# 十、动画

- 需要先生成一个动画控制器，然后将该动画生成器挂载到Gris游戏物体上
- 然后选中多张图片拖放到`Gris`游戏物体上，会自动生成一个以图片顺序的动画，此时动画控制器上就会拥有该动画。

```c#
//选择播放动画控制器中名为run的动画
animator.Play("run");
//控制动画播放速度
animator.speed=2;
```

> - 可以在动画控制器中添加一些参数，以当做某种动画的执行条件,如图所示，添加Speed参数
> - ![image-20250117172648238](unityAPI.assets/image-20250117172648238.png)
> - 当执行以下代码时，Gris会执行奔跑动画

```c#
animator.Play("Idle");//播放Idle动画
animator.SetFloat("Speed",1);  //设置动画Speed参数的值为1（Speed为自己定义的）
if (animator.GetFloat("Speed") >= 1)
{
    animator.Play("Run");
}
```

#### 二、动画间的转换

> - 淡入淡出式的转换动画

```c#
//淡入淡出式的转换为目标动画，转换时间为1
animator.CrossFade("Run",1);

//淡入淡出式的转换为目标动画，转换时间为1s
animator.CrossFadeInFixedTime("Walk", 1);
```

> - 如图所示，可以添加各动画之间的转换条件，通过改变条件值来达到动画的顺畅转换
> - ![image-20250117205513316](unityAPI.assets/image-20250117205513316.png)

```c#
//水平轴的值传递给Speed参数
animator.SetFloat("Speed", Input.GetAxisRaw("Horizontal"));
```

# 十一、时间

> - 时间常用的方法

```c#
//Time.timeScale值默认为1，可以更改其大小来达到游戏时间加快或放慢的目的
print(Time.timeScale+"时间流逝的标度，可以用来控制游戏时间流失的快慢");
//时间暂停
Time.timeScale=0;
//10倍速
Time.timeScale=10;
//不受timeScale影响的帧间隔时间
Time.unscaledDeltaTime;
//以下时间语句的输出受上述时间流度的影响
print("完成上一帧所用的时间（以秒为单位）" + Time.deltaTime);	//帧间隔时间
print("执行物理或者其他固定帧率更新的时间间隔" + Time.fixedDeltaTime);
print("自游戏启动以来的总时间（以物理或者其他固定帧率更新的时间间隔累积计算的）" + Time.fixedTime);
print("游戏启动以来的总时间" + Time.time); //与上一个方法基本相同
```

# 十二、数学函数（Math与Mathf）

### 1、普通数学函数

```c#
//Math：属于 C# 标准库（System 命名空间），的 数学运算。
//Mathf：是 Unity 自定义的工具类（UnityEngine 命名空间），更贴合游戏开发中对性能和内存的需求。
print(Mathf.PI);
print(Mathf.Abs(-1));   //取绝对值
print(Mathf.CeilToInt(1.1f));  //向上取整
print(Mathf.FloorToInt(1.3f)); //向下取整
print(Mathf.Clamp(10,11,20));   //夹紧函数,比小的还小就取小的，比大的还大就取大的。位于中间就取自己
//一个数的n次幂
print(Mathf.Pow(4, 2)); //4的二次幂
//四舍五入
print(Mathf.RoundToInt(4.3f));
//返回一个数的平方根
print(Mathf.Sqrt(4));
//判断一个数是否是二的n次方
print(Mathf.IsPowerOfTwo(4));   //返回布尔值 
//判断正负数
print(Mathf.Sign(1));   //返回1or0，0被判断为正数
```

### 2、插值运算

```c#
//插值运算一
//Lerp函数,start永远不会等于10，只会无限接近
start = Mathf.Lerp(start, 10, Time.deltaTime);
//运算公式：start=start+(10-start)*deltaT
//print(start);

//插值运算二
//匀速变化插值，最终可以达到10
time += Time.deltaTime;
result = Mathf.Lerp(0, 10, time);
print(result);

//插值运算三
//平滑插值，以0.01f的差值大小从endTime变小到0
endTime = Mathf.MoveTowards(endTime, 0, 0.01f);
```

### 3、a物体匀速追可移动的b物体

```c#
public Transform b;
Vector3 bNewPos;
Vector3 stratPos;
float time = 0;
private Vector3 pos;
// Start is called before the first frame update
void Start()
{
    pos = transform.position;
    stratPos = transform.position;
    bNewPos = b.position;

}

// Update is called once per frame
void Update()
{
    //如果b进行了移动，则重新计时
    if(bNewPos!= b.position)
    {
        time = 0;
        bNewPos = b.position;
        stratPos = transform.position;
    }
    time += Time.deltaTime;
    pos.x = Mathf.Lerp(stratPos.x, b.position.x, time);
    pos.y = Mathf.Lerp(stratPos.y, b.position.y, time  );
    pos.z = Mathf.Lerp(stratPos.z, b.position.z, time  );
    print(pos);
    transform.position = pos;
}
```

### 4、三角函数

- Mathf中的三角函数相关函数，传入的参数需要是弧度值

```c#
//弧度转角度
float rad = Mathf.PI;
float angle = rad * Mathf.Rad2Deg;
//角度转弧度
angle = 360;
rad = 360 * Mathf.Deg2Rad;

//三角函数和反三角函数
print(Mathf.Sin(30 * Mathf.Deg2Rad));
print(Mathf.Rad2Deg*Mathf.Asin(0.5f));//得到的是弧度，需要转为角度


```

### 5、向量的点乘与叉乘

```c#
//通过点乘公式算出两个向量的夹角（但不能判断在左侧还是右侧）
//先算两个单位向量的点乘
float dotResult = Vector3.Dot(this.transform.forward, (target.position - this.transform.position).normalized);
//再使用反三角函数计算夹角
print(MathF.Acos(dotResult)*Mathf.Rad2Deg);

//或直接使用函数
print("角度" + Vector3.Angle((target.position - this.transform.position), this.transform.forward));

//叉乘运算
Vector3 c = Vector3.Cross(A.position,B.position);
	if(c.y>0)
        print("B在A的右侧");
	if(c.y<0)
        print("B在A的左侧");
```



![image-20250902150701447](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20250902150701447.png)

# 十三、随机数

```C#
print("随机出的旋转数是(以四元数形式表示)" + Random.rotation);//Unity上的旋转角度为欧拉角（三个数表示）
print("随机出的旋转数是(以欧拉角形式表示)" + Random.rotation.eulerAngles);
print(gameObject.transform.rotation.eulerAngles + "随机生成的四元数转为欧拉角");
print(Quaternion.Euler(gameObject.transform.rotation.eulerAngles) + "欧拉角转四元数");
print(Random.value + "随机出[0,1]之间的浮点数");
print(Random.insideUnitCircle + "在（-1，-1）~（1,1）范围内随机生成的Vector2向量");

//静态函数
print(Random.Range(0, 4) + "在区间[0,4)生成随机整数");
print(Random.Range(0, 4f) + "在区间[0,4]生成随机浮点数");
Random.InitState(4);	//作用是初始化随机数生成器的状态,参数越小随机数重复率越大
print(Random.Range(0, 4f) + "在区间[0,4]");
```

# 十四、鼠标检测

```c#
//仅仅鼠标左键
private void OnMouseDown()
{
    print("在Gris上按下了鼠标");
}
private void OnMouseUp()
{
    print("在Gris上按下的鼠标抬起了");
}
private void OnMouseDrag()
{
    print("在Gris身上用鼠标进行拖拽");
}
private void OnMouseEnter()
{
    print("鼠标移入了Gris上");
}
private void OnMouseExit() {
    print("鼠标移出了Gris");
}
private void OnMouseOver()
{
    print("鼠标悬停在了Gris上");
}
private void OnMouseUpAsButton()
{
    print("在Gris上按下的鼠标在Gris上松开了");
}

//打印鼠标在屏幕中的位置，屏幕1左下角是（0,0）位置
print(Input.mousePosition);

//鼠标某个键被按下(0-左，1-中，2-右)，按下的瞬间进入一次
if (Input.GetMouseButtonDown(0))
{
    print("按下了鼠标左键");
}
//鼠标抬起瞬间 进入
if (Input.GetMouseButtonUp(0))
{
    print("鼠标抬起了左键");
}
//鼠标按住不放 一直进入
if (Input.GetMouseButton(0))
{
    print("鼠标抬起了左键");
}
```

# 十五、协程

- 什么是协程：协程（协同程序），程序顺序执行，面对非常耗时的进程在这个协程中执行异步操作，比如下载文件。

```c#
//协程的定义
IEnumerator ChangeState()//定义名为ChangeState的协程
{
    yield return new WaitForSeconds(2);//暂停几秒（挂起协程）
    animator.Play("Walk");
    yield return new WaitForSeconds(3);
    animator.Play("Run");
    //以下均为等待一帧
    yield return null;
    yield return 1;
    yield return 20281;
}

//协程的开启与停止 （一对一）,但执行以下语句是不能正确停止协程的
StartCoroutine("ChangeState");
StopCoroutine("ChangeState");

StartCoroutine(ChangeState());
StopCoroutine(ChangeState());
//正确停止协程语句，需先赋值给一个协程型变量
IEnumerator ie = ChangeState();
StartCoroutine(ie);
StopCoroutine(ie);

StopAllCoroutines();//暴力停止所有协程
```

# 十六、延迟调用

```c#
public GameObject Grisgo;
void Start()
{
    //延迟3秒调用CreateGris函数
    Invoke("CreateGris", 3);
}
private void CreateGris()
{
    Instantiate(Grisgo);//生成一个Grisgo物体
}

//功能：重复调用CreateGris函数，第一个1是第一次调用的延迟时间，第二个一是后续重复的延迟时间
InvokeRepeating("CreateGris", 1, 1);
//停止
CancelInvoke("CreateGris");//停止一个
CancelInvoke();//停止所有
//输出代码中是否有延迟调用CreateGrisgo函数，输出为布尔值
print(IsInvoking("CreateGris"));
```

# 十七、刚体

### 1、让物体移动的三种方法

- 在 Unity 中，给物体添加 `Rigidbody` 或 `Rigidbody2D` 组件后，物体会受到物理引擎的控制，表现出真实的物理行为。

```c#
void Start()
{
    //获取子物体的刚体组件
    rd = GetComponentInChildren<Rigidbody2D>();
    print(rd.position);
    print(rd.gravityScale + ",该物体所受重力影响的程度");
    
    //第一种方法，通过刚体给力
    //添加相对于世界坐标方向的力
    //对物体施加一个大小为10方向为水平向右的力（保持不变的力）
    rd.AddForce(Vector2.right * 10);//在Start中运行，结果就是一个瞬时力
    //对物体施加一个瞬时力
    rd.AddForce(Vector2.right * 5,ForceMode2D.Impulse);
    
    //第二种方法，通过刚体直接给初速度
    //直接作用到刚体的速度上(只给一个初速度)
    rd.velocity = Vector2.right * movespeed;
    
    //第三种方法，通过Transform直接进行位移
    //以自身坐标系方向进行移动
    Grisgo.transform.Translate(Vector2.left * movespeed,Space.Self);
    //以世界坐标系方向进行移动
    Grisgo.transform.Translate(Vector2.left * movespeed,Space.World);
    
    //旋转九十度
    rd.MoveRotation(90);
    //以自身坐标方向，v3为（0,0,1),因此是z轴朝向时，绕着Z轴顺时针旋转为其旋转方向
    Grisgo.transform.Rotate(v3);
    //绕着某个轴（下为Z轴）进行旋转，单位为一度
    Grisgo.transform.Rotate(Vector3.forward, 1);
}
//物理系统应该放在FixedUpdate里
void FixedUpdate()
{
    //控制Gris物体随时间水平向右移动
    rd.MovePosition(rd.position + Vector2.right * movespeed * Time.fixedDeltaTime);
    //不停地旋转，∠+△∠
	rd.MoveRotation(rd.rotation+angle*Time.fixedDeltaTime);
} 
```

### 2、添加相对于本地坐标的力

```c#
rd.AddForce(transform.forward * 10);

rd.AddRelativeForce(Vector2.forward * 10);
```

### 3、施加扭矩使物体旋转

```c#
//添加扭矩让其旋转
//相对世界坐标
rb.AddTorque(Vector3.up * 10);
//相对本地坐标
rb.AddRelativeTorque(Vector3.up * 10);

 //旋转九十度
rd.MoveRotation(90);
```

### 4、Constant Force组件

- 如下图所示，可以为某物体添加一个该组件，十分方便的为其施加力和扭矩。

![image-20250703203516884](unityAPI.assets/image-20250703203516884.png)

### 5、刚体的休眠

- 为了节约性能，刚体会休眠。例如当物体下落到平台后，平台旋转使物体悬空，此时物体不会下落。可以使用以下代码防止休眠

```c#
if(rigidBody.IsSleeping()){
    rigidBody.WakeUp();
}
```



# 十八、音频

### 1、代码控制播放停止

- 音频组件：AudioSource，音频文件数据类型：AudioClip

```c#
void Start()
{
    audioSource =GetComponent<AudioSource>();
    audioSource.clip=music;
    audioSource.Play();
    //从音乐的第三秒开始播放
    audioSource.time = 3;
}
void Update()
{
    //mute仅是将其静音
    if (audioSource.mute == false&&Input.GetKeyDown(KeyCode.B))
    {
        audioSource.mute = true;
    }
    else if (audioSource.mute == true && Input.GetKeyDown(KeyCode.B))
    {
        audioSource.mute = false;
    }
    //暂停
    if (Input.GetKeyDown(KeyCode.P))
    {
        pausestate = !pausestate;
        if (pausestate)
        {
            audioSource.Pause();
        }
        else
        {
            audioSource.UnPause();
        }
    }
    //停止，再次播放时只能从头开始，只有play可以从头开始播放
    if (Input.GetKeyDown(KeyCode.S))
    {
        audioSource.Stop();
    }
    //摁下k键播放一次sound音频，声音规模为1
    if (Input.GetKeyDown(KeyCode.K))
    {
        //AudioSource.PlayOneShot(sound, 1);
        //生成一个音频对象在transform.position坐标处，播放一次后消失（耳朵在MainCamera处）
        AudioSource.PlayClipAtPoint(sound,transform.position);
    }

}
```

==componentname.methodname()的形式来对物体进行各种操作==

### 2、如何检测音效播放完毕和动态控制音效

  ```c#
  public AudioClip audioclip; //已经拖动赋值
  public AudioSource audioSource;
  // Start is called before the first frame update
  void Start()
  {
      audioSource = GetComponent<AudioSource>();
      audioSource.clip = audioclip; //更改音源
      audioSource.Play();
  }
  ```

# 十九、麦克风

- 以下代码可以实现按住空格录音，松下自动播放

```c#
AudioSource aus;
private AudioClip ac;
// Start is called before the first frame update
void Start()
{
    if (this.GetComponent<AudioSource>() == null)
    {
        this.AddComponent<AudioSource>();
    }
    aus = this.GetComponent<AudioSource>();
    //获取所有麦克风设备
    string[] strs = Microphone.devices;
    for(int i=0; i < strs.Length; i++)
    {
        print(strs[i]);
    }
    
}

// Update is called once per frame
void Update()
{
    if (Input.GetKeyDown(KeyCode.Space))
    {
        #region 开始录制
        //参数一：设备名 传空使用默认设备
        //参数二：超过录制长度后是否重头录制
        //参数三、四：时长、采样率
        ac = Microphone.Start(null, false, 10, 44100);
        
        #endregion
    }
    //停止录制
    if (Input.GetKeyUp(KeyCode.Space))
    {
        Microphone.End(null);
        aus.clip = ac;
        aus.Play();
    }
}
```

# 十九、碰撞

- 只要挂载的对象能和别的物体产生碰撞和触发，以下函数就可以对应的使用。
- 如果一个异性物体，刚体在父对象上，脚本必须挂载到父对象上才能碰撞检测

#### 一、碰撞

```c#
//碰撞检测，要有受力碰撞，穿模情况下不会实现
private void OnCollisionEnter2D(Collision2D collision)
{
    //输出与自己相撞的物体的名字
    Debug.Log(collision.gameObject.name);
    //得到与自己相撞的物体的组件
    print(collision.collider);
        
}

private void OnCollisionStay2D(Collision2D collision)
{
    Debug.Log("在碰撞器里");
}

private void OnCollisionExit2D(Collision2D collision)
{
    Debug.Log("离开碰撞检测");
}
```

#### 二、触发

```c#
//触发检测，只有穿模情况下才可实现，受力碰撞不可以
private void OnTriggerEnter2D(Collider2D collision)
{
    Debug.Log(collision.gameObject.name+"穿模");
}
private void OnTriggerStay2D(Collider2D collision)
{
    Debug.Log("在触发器里");
}
private void OnTriggerExit2D(Collider2D collision)
{
    Debug.Log("从触发器里移出");
}
```

# 二十、资源加载

- 准备工作：首先在Assets文件夹内创建Resources文件夹，然后将需要加载的资源放到该文件夹下

> -  Resources.Load<T>("路径")；

```c#
//加载完毕会返回一个对应类型的变量
Resources.Load<AudioClip>("sound");
Resources.Load<MonoScript>("TestScript");
```

```c#
//gameObject.transform.position坐标在播放sound音频功能
AudioClip clip = Resources.Load<AudioClip>("sound");
AudioSource.PlayClipAtPoint(clip,gameObject.transform.position);
//生成Gris物体功能
Instantiate(Resources.Load<GameObject>("Prefabs/Gris物体功能"));//生成的Gris物体位置不定
//生成的Gris物体位置transform.position，方向为默认
Instantiate(Resources.Load<GameObject>("Prefabs/Gris"),transform.position, Quaternion.identity);
```

> - 当Resources.Load<T>("路径")；不指定对象类型时

```c#
//默认类型为Object
Object obj = Resources.Load("sound");
AudioClip aud=obj as AudioClip;//将Object类型转换为AudioClip类型，或强转AudioClip aud=(AudioClip)obj;
AudioSource.PlayClipAtPoint(aud,transform.position);
```

> - Resources.LoadAll<T>("")；

```c#
//加载子目录Prefabs下的所有AudioClip类型的对象，返回值为AudioClip数组
Resources.LoadAll<AudioClip>("Prefabs");
```

#### 二、场景资源加载(using UnityEngine.SceneManagement;)

- 直接加载场景资源加载的两种方法

> - 第一种方法是使用场景标号，标号在File->Bulid Setting里查看（需要手动将场景添加到Scenes In Bulid中）
> - 第二种方法是直接填写场景名

```c#
SceneManager.LoadScene(1);
SceneManager.LoadScene("TriggerTest");
```

- 异步加载场景资源加载的两种方法(常用)

> - 第一种方法如下

```c#
SceneManager.LoadSceneAsync(1);
```

> - 第二种方法是使用协程

```c#
 void Update()
 {
     if (Input.GetKeyDown(KeyCode.Space))
     {
         StartCoroutine(LoadNextAsyncScene());
     }
     if (Input.anyKeyDown && ao.progress >= 0.9f)
     {
         ao.allowSceneActivation = true;
     }
 } 
 //定义协程
 IEnumerator LoadNextAsyncScene()
 {
     //SceneManager.LoadSceneAsync(1);的返回值为AsyncOperation类型
     ao =SceneManager.LoadSceneAsync(1);//在执行该句时场景1就开始加载
     ao.allowSceneActivation =false;//场景加载完毕后不允许自动激活
     //可以通过ao.progress产看当前场景加载进度
     while (ao.progress < 0.9f)
     {
         //当场景加载进度小于90%时，挂起场景，让其一直加载，直到加载基本完成
         yield return null;
     }
 }
```

# 二十一、射线检测



- 代码示例

> - 被检测物需挂载collider组件

```c#
Physics.Raycast(transform.position,Vector3.forward,2);//参数分别是射线检测起点、方向、距离，返回值为bool型

RaycastHit hit;
Physics.Raycast(Vector3 origin, Vector3 direction, out hit, float maxDistance);//参数分别是射线检测起点、方向、碰撞点信息、距离。
```

可以通过hit.xx来访问射线碰撞点的各种信息。

# 二十二、变量显示与不显示

- **强制显示私有或保护的变量**：只需在变量定义前加“[SerializeField]”

如下例所示，可以在当该脚本被挂载在某物体上时，可以在Inspector窗口改变privateInt变量

```c#
[SerializeField]
private int privateInt=10;
```

- **公共变量不让显示**：[HideInInspector]

```c#
[HideInInspector]
publice int publiceInt=20;
```

注意：字典和自定义类型不可被Inspector显示

- **让自定义变量可以被现实**（如类、结构体）：[System.Serializable]

```c#
[System.Serializable]
public class Myclass
{
    public int age;
    public bool sex;
}
```



