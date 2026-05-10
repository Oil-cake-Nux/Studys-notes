# 一、UI基础知识

- Canvas为画布，UI组件都在Canvas上创建
- EvevtSystem：当创建画布时，系统会自动创建相应的EvevtSystem，其作用是ui上的一些触发事件
- 多个画布叠加的显示在游戏视野当中

## 1、Image与RawImageUI

### Image

- 需要先将照片类型调整为Sprite（2D and UI）类型后，才可以在ImageUI中选择该图片，多用于小图

- 使用最多的为Sliced模式，可以设置边框，拉伸后边框的大小不变

  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251210150316123.png" alt="image-20251210150316123" style="zoom: 50%;" />

  ### RawImage

  常用于背景图等大图，图片源可以是任何图像纹理。
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251210155039466.png" alt="image-20251210155039466" style="zoom: 50%;" />

  

## 2、ButtonUI

- 创建ButtonUI后会其内置一个TextUI
- 以下可以调整Button的正常颜色、高亮颜色和摁下颜色

![image-20250611201941455](UnityUI.assets/image-20250611201941455.png)

### 异形按钮

- 按钮是一个矩形，无论更换为什么样的图片，整个矩形内点击任何地方都会触发按钮。那么如何实现异形按钮呢？
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251215153350796.png" alt="image-20251215153350796" style="zoom: 50%;" />

 方法一：在一个图片下添加按钮，然后在按钮下边添加多个透明图片，将这些透明图片组合成异形按钮的大致轮廓即可
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251215153809724.png" alt="image-20251215153809724" style="zoom: 50%;" />

方法二：通过代码改变图片透明度
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251215154413424.png" alt="image-20251215154413424" style="zoom:50%;" />

## 3、锚点和中心点

可以选择某UI的锚点

- 锚点与UI物体的中心点会保持固定的距离，因此无论屏幕如何变化，该UI物体的位置与锚点的相对位置都是不变的
- 中心点即是UI物体计算与锚点相对位置的点

```c#
public RectTransform targetUI;
//使用targetUI.anchoredPosition可以得到UI中心点相对于锚点的位置
targetUI.anchoredPosition = Vector2.zero;
```

## 4、输入框UI

- UI结构：创建该UI如图所示：Placeholder为提示输入信息、Text为实际输入信息。

![image-20250612133645159](UnityUI.assets/image-20250612133645159.png)

- 当输入框内信息为密码时，可如下设置来隐藏实际输入

![image-20250612133947207](UnityUI.assets/image-20250612133947207.png)

## 5、ToggleUI

Toggle 只有 “选中” 和 “未选中” 两种状态，监听返回的 bool 值直接告诉你它现在是哪种状态：

✅ `true` = Toggle 被选中（勾选 / 激活）；

❌ `false` = Toggle 未被选中（取消勾选 / 未激活）。

- UI结构：创建该UI结构如图所示：Background为白色背景部分，Checkmark为对号图标，Label为Text部分
- ![image-20250612152048926](UnityUI.assets/image-20250612152048926.png)![image-20250612152010021](UnityUI.assets/image-20250612152010021.png)

### （1）、Toggle群组

- 创建空物体后为其添加Toggle Ground组件，再将数个ToggleUI物体添加为其子物体，最后在所有ToggleUI物体的“Ground”下拖动赋值为该空物体

- 作用：一个Ground的Toggle，最多只能有一个被勾选的UI
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251210170230946.png" alt="image-20251210170230946" style="zoom:50%;" />

## 6、Silder进度UI

- 可以获取value的值来看Silder进度占比

  监听会返回一个float值
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251211152506226.png" alt="image-20251211152506226" style="zoom: 50%;" />

## 7、边框

- 设置边框作用：通过Sprite editor编辑图片，为图片设置边框，再将使用该图片的UI的Image Type设置为Sliced，则边框部分不会随着该UI的大小而变的更宽，只会更长。

![image-20250612162704975](UnityUI.assets/image-20250612162704975.png)

## 8、TextUI组件

可以使用富文本，来只改变一个text中的部分字体的格式，必须要勾选Rich Text。

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251210154105382.png" alt="image-20251210154105382" style="zoom: 50%;" />

## 9、InputFiled组件

- 该组件是输入框组件，**用于接收、显示和编辑用户文本输入**的核心交互组件
- 该组件有两种监听方式：一种是文本框内内容变化就触发、一种是结束输入才触发。触发后都会将文本框内的新内容返回
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251211141304359.png" alt="image-20251211141304359" style="zoom: 50%;" />

## 10、Scrollar与ScrollViewUI

触发监听会返回float值，Scrollar一定配合ScrollView使用

### Scrollar

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251211160908673.png" alt="image-20251211160908673" style="zoom:50%;" />

### ScrollView

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251211161742733.png" alt="image-20251211161742733" style="zoom:50%;" />

## 11、DropDownUI

修改时会触发，触发后返回对应选项的索引值。

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251211172420089.png" alt="image-20251211172420089" style="zoom: 80%;" />

## 12、打图集

- 什么是打图集？

DrawCall是cup通知Gpu处理一次渲染的命令，DC很多时会使游戏卡顿，因此需要将多张小图，打包为一个大图，从而减少DC次数

## 13、UI事件监听接口

使用方式：继承以下接口，然后实现接口中的函数即可。在该物体上对应的事件被监听到时就会调用该函数。
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251212141714792.png" alt="image-20251212141714792" style="zoom: 50%;" />

继承的函数中都会有一个参数：eventData，可以使用eventData.xxx,来进行更多功能的拓展
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251212150945331.png" alt="image-20251212150945331" style="zoom:50%;" />

### EventTrigger组件

在需要的UI中添加Event Trigger组件，然后可以添加不同触发条件的事件，再将事件关联对应的函数，在触发时就会执行对应的函数，而不用再像上边的一样继承接口，重写函数。
![image-20251212171029014](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251212171029014.png)

# 六大基础组件

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251209165546199.png" alt="image-20251209165546199" style="zoom: 25%;" />

## Canvas四大组件

### 一、Canvas 组件（UI 根容器）



| 属性名                         | 所有选项 / 含义                                              |
| ------------------------------ | ------------------------------------------------------------ |
| **Render Mode**                | 共 3 种模式：<br />1. `Screen Space - Overlay`：UI 直接覆盖屏幕，不依赖相机，自动适配（截图中模式）<br />2. `Screen Space - Camera`：UI 显示在指定相机前方，受相机裁剪 / 景深影响<br />3. `World Space`：UI 作为 3D 物体存在于场景中（如角色血条） |
| **Pixel Perfect**              | ✅勾选：强制像素对齐，减少低分辨率模糊；<br />❌未勾选：布局更灵活，低分辨率可能模糊 |
| **Sort Order**                 | 整数（正负均可）：控制多 Canvas 渲染层级，数值越大越靠上显示 |
| **Target Display**             | 下拉选项（Display 1/2/…）：指定 UI 显示的显示器（多显示器场景用） |
| **Additional Shader Channels** | - `Nothing`（默认）：不开启额外通道- `TexCoord1/2/3`/`Normal`/`Tangent`：自定义 UI Shader 时启用对应顶点通道 |

### 二、Rect Transform 组件（UI 专属变换）

| 属性名                          | 所有选项 / 含义                                              |
| ------------------------------- | ------------------------------------------------------------ |
| **Pos X/Y/Z**                   | 含义由锚点决定：<br />1. 锚点是 “单个点”：UI 轴心相对锚点的偏移量<br />2. 锚点是 “拉伸区域”：UI 中心相对锚点区域中心的偏移量 |
| **Width/Height**                | 锚点非完全拉伸时：手动编辑固定宽高；锚点完全拉伸时：由锚点区域自动决定 |
| **Anchors（Min X/Y、Max X/Y）** | 取值 0~1，控制适配规则：<br />1. `Min = Max`：锚点为单个点，UI 不随父对象拉伸<br />2. `Min < Max`：锚点为拉伸区域，UI 随父对象同步伸缩 |
| **Pivot（X/Y）**                | 取值 0~1，是 UI 旋转 / 缩放的轴心：(0,0)= 左下角；(0.5,0.5)= 中心；(1,1)= 右上角 |
| **Rotation**                    | X/Y/Z 轴旋转角度（单位：度），绕 Pivot 旋转                  |
| **Scale**                       | X/Y/Z 轴缩放比例；Scale 为负数时 UI 反转（可能被交互忽略）   |

### 三、Canvas Scaler 组件（UI 适配控制）

| 模式分类                                                     | 子属性及所有选项 / 含义                                      |
| ------------------------------------------------------------ | ------------------------------------------------------------ |
| **① Constant Pixel Size**（截图中模式）<br />该模式下无论屏幕像素如何，UI控件像素大小都不变 | - `Scale Factor`：整体缩放 UI 像素尺寸（值越大 UI 显示越大）<br />- `Reference Pixels Per Unit`：unity一个单位中存在多少个像素，UI 与 Sprite 的 “像素 / 单位” 比例（需与 Sprite 的该属性一致） |
| **② Scale With Screen Size**<br />此模式下UI控件的大小会随屏幕自适应变化 | - `Reference Resolution`：UI参考分辨率（如 1920x1080）<br />- `Screen Match Mode`：<br />1. `Match Width Or Height`：按宽 / 高较小比例缩放（可调 Match 权重）<br />2. `Expand`：画布实际尺寸大于Reference Resolution，最大程度的缩小UI元素，保留所有UI控件（可能留黑边）<br />3. `Shrink`：画布实际尺寸小于Reference Resolution，最大程度的放大UI元素（可能裁剪）<br />- `Reference Pixels Per Unit`：同前 |
| **③ Constant Physical Size**<br />恒定物理模式，             | - `Physical Unit`：UI 的物理单位（厘米 / 英寸 / 点）<br />- `Fallback Screen DPI`：DPI就是单位物理范围内像素点的数量，手机肯定大于电脑。设备无 DPI 时的默认值<br />- `Default Sprite DPI`：Sprite 默认 DPI<br />- `Reference Pixels Per Unit`：同前 |

### 四、Graphic Raycaster 组件（UI 交互检测）

| 属性名                       | 所有选项 / 含义                                              |
| ---------------------------- | ------------------------------------------------------------ |
| **Ignore Reversed Graphics** | ✅勾选：UI模型反转后会变得不能交互（如Button的点击）；<br />❌未勾选：反转 UI 仍可响应 |
| **Blocking Objects**         | - `None`（截图中选项）：仅 UI 参与交互，非 UI 物体不阻挡射线<br />- `Two D`：2D 物体（带 Collider 2D）阻挡射线<br />- `Three D`：3D 物体（带 Collider）阻挡射线- `All`：2D+3D 物体均阻挡射线 |
| **Blocking Mask**            | Layer Mask（截图中`Everything`）：仅当 Blocking Objects 非 None 时生效，选择可阻挡射线的物体层 |

## EventSystem二大组件

### Event System 组件（UI 交互核心管理器）

| 属性名                     | 所有选项 / 含义                                              |
| -------------------------- | ------------------------------------------------------------ |
| **First Selected**         | <br />下拉选择 GameObject：- `None (GameObject)`（截图中选项）：无初始选中的 UI 元素<br />- 选择某 UI 对象：进入场景时自动选中该 UI（如输入框自动获得焦点） |
| **Send Navigation Events** | 布尔值：✅勾选（截图中状态）：允许发送 “导航事件”（如键盘上下左右键切换选中的 UI 元素）<br />❌未勾选：禁用键盘导航交互 |
| **Drag Threshold**         | 整数（截图中为`10`）：判定 “点击” 与 “拖拽” 的像素阈值 —— 当指针移动超过该像素数时，判定为拖拽操作 |

### Standalone Input Module 组件（独立平台输入模块）

| 属性名                           | 所有选项 / 含义                                              |
| -------------------------------- | ------------------------------------------------------------ |
| **Send Pointer Hover To Parent** | 布尔值（截图中为勾选状态）：✅勾选：指针悬停在子 UI 上时，悬停事件会同步传递给父 UI 对象❌未勾选：悬停事件仅触发在子 UI 上 |
| **Horizontal Axis**              | 字符串（截图中为`Horizontal`）：对应 Unity Input Manager 中 “水平导航” 的轴名（控制键盘左右导航） |
| **Vertical Axis**                | 字符串（截图中为`Vertical`）：对应 Unity Input Manager 中 “垂直导航” 的轴名（控制键盘上下导航） |
| **Submit Button**                | 字符串（截图中为`Submit`）：对应 Unity Input Manager 中 “提交” 操作的按键名（如 Enter 键触发 UI 提交） |
| **Cancel Button**                | 字符串（截图中为`Cancel`）：对应 Unity Input Manager 中 “取消” 操作的按键名（如 Esc 键触发 UI 取消） |
| **Input Actions Per Second**     | 整数（截图中为`10`）：键盘长按导航时，每秒允许键盘/控制器输入的数量 |
| **Repeat Delay**                 | 浮点数（截图中为`0.5`）：键盘长按后，开始 “重复触发导航事件” 的延迟时间（单位：秒） |

## RectRransform组件

1、锚点是相对于父对象的：

- 锚点与UI物体的中心点会保持固定的距离，因此无论屏幕如何变化，该UI物体的位置与锚点的相对位置都是不变的
- 中心点即Pivot是UI物体计算与锚点相对位置的点

如果锚点是点，那么无论画面如何变化，UI元素与锚点的相对位置都不会变，用于大部分UI
如果锚点是范围，那么UI元素的上下左右边相对于锚点范围的上下左右边都不会改变，常用于背景图
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251210144606464.png" alt="image-20251210144606464" style="zoom: 50%;" />
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251210145256746.png" alt="image-20251210145256746" style="zoom:50%;" />

# 将屏幕坐标转换为UI本地坐标系下的点

此功能多用于拖拽。

主要函数就是下图所示的函数：作用是将eventData.position传过来的相对于屏幕坐标系下的点转化为相对于父坐标系下的点，然后赋值给nowPos并输出。

此时将nowPos赋值给该UI组件的本地坐标，此时拖拽时就会使UI与鼠标同位置一起移动。
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251215140117047.png" alt="image-20251215140117047" style="zoom:50%;" />

# Mask遮罩

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251215142346640.png" alt="image-20251215142346640" style="zoom: 50%;" />

# 模型和粒子特效显示在UI之前

粒子特效

# 自动布局

使用自动布局组件，控制其子对象自动布局.

- 水平垂直布局组件
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251215155126387.png" alt="image-20251215155126387" style="zoom:50%;" />

- 网格布局组件：相当于同时使用了水平、垂直布局组件
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251215162231420.png" alt="image-20251215162231420" style="zoom:50%;" />

- 内容大小适配器：根据自生子物体的大小来自动调控自身大小
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251215162625401.png" alt="image-20251215162625401" style="zoom:50%;" />

- 宽高比适配器
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251215163301720.png" alt="image-20251215163301720" style="zoom:50%;" />





