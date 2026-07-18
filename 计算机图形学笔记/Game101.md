大佬课程笔记主页：[标签: GAMES101 | Doraemonzzz](https://doraemonzzz.com/tags/GAMES101/page/4/)

GUI：GraphicalUserInterface就是图形用户接口

课程目录：

# ![image-20260410212443974](assets/image-20260410212443974.png)光栅化

几何

光线追踪

动画/模拟

> - 向量点乘：就是向量对应的元素相乘再相加
>   叉乘：使用右手螺旋，AxB那么就是由A转向B，然后拇指的方向
>
> - 叉乘的作用：判断两向量的相对方向，如果BxA得负，那么A向量在B的右侧

![image-20260410215745909](assets/image-20260410215745909.png)

> - 线性变换：向量A可以通过以下方式变换到另一个向量B，那么此变换被称为线性变换
>   ![image-20260411133455253](assets/image-20260411133455253.png)

- ==使用三个数表示二维向量或点==

<img src="assets/image-20260411134542947.png" alt="image-20260411134542947" style="zoom: 50%;" />

> 为什么使用以上的方式区别点和向量？
> 因为向量平移不会改变自己，因此使用（x，y，0）表示向量不受平移影响，而点会受平移影响
> 并且这样定义，完全复合向量和点的加减规则，注：两点相加结果为两点的中点
> <img src="assets/image-20260411135005683.png" alt="image-20260411135005683" style="zoom:50%;" />

- 约定俗成的规则：相机的位置及角度：（0，0，0）位置朝向-Z轴，正上方为Y轴

#### 模型变换 vs 视角变换

1. 模型变换（Model Transform）

**作用**：把物体放到世界里。

- 移动物体位置：平移
- 改变物体大小：缩放
- 旋转物体朝向：旋转

**一句话**：

**物体在动，相机没动。**

2. 视角变换（View Transform）

**作用**：把相机放到世界里，确定从哪里看、看哪里、头顶朝哪。

- 相机位置
- 相机看向的点
- 相机的上方向

**一句话**：

**相机在动，物体没动。**

------

核心区别（最关键）

1. **模型变换**：改变物体本身在世界中的姿态
2. **视角变换**：改变观察点，相当于移动相机

==难点：透视投影的坐标变换==

首先使用如下图所示的情况计算出挤压后的x，y坐标与原坐标的关系，然后再推出变换矩阵的第一种形态,再由近裁剪面和远裁剪面中心点在挤压过程中不变的特性，进而得出
<img src="assets/image-20260411173523445.png" alt="image-20260411173523445" style="zoom: 33%;" /><img src="assets/image-20260411173620098.png" alt="image-20260411173620098" style="zoom: 33%;" />

<img src="assets/image-20260411173637458.png" alt="image-20260411173637458" style="zoom: 33%;" /><img src="assets/image-20260411173912570.png" alt="image-20260411173912570" style="zoom:33%;" />
<img src="assets/image-20260412143504368.png" alt="image-20260412143504368" style="zoom:33%;" />

### 傅里叶变换相关

#### 走样（Aliases）现象

对于不同频率的函数进行相同频率的采样，会得出不同效果的函数复原，并且频率越高的函数，复原度越低。
![[Pasted image 20260502154758.png]]
![image-20260412171854400](assets/image-20260412171854400.png)

**走样问题可以总结如下：**

> - 锯齿：空间采样
> - 摩尔纹：图像欠采样
> - 车轮效应：时间中采样
> - 还有很多
>
> 走样问题的背后：
>
> - 信号变化太快（高频），但采样太慢

### 抗锯齿

**抗锯齿的本质：先滤波，再采样**

> 正确顺序是：
>
> - 先做低通滤波（去掉过高频率）
> - 再采样
>
> 直观理解：
>
> - 一个像素不应该只看中心点，而应该代表“这个像素小方块区域里的平均值”
> - 靠近三角形边缘的像素，不该是纯黑或纯白，而应该是中间灰度
>
> 所以抗锯齿本质上是在做：
>
> - 对像素覆盖区域求平均

#### 抗锯齿的底层逻辑

![img](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture6/20.jpg)

==可以看笔记：[GAMES101 Lecture 6 Rasterization 2  (Antialiasing and Z-Buffering) | Doraemonzzz](https://doraemonzzz.com/2022/09/17/2022-9-17-GAMES101-Lecture-6-Rasterization-2/#反走样-pre-filter)==

==在图像里，**频率指的是像素颜色 / 亮度变化的快慢**==，因此

- **低频**：颜色平滑、渐变、大面积一致，变化很慢（如纯色背景、天空）
- **高频**：颜色 / 亮度**突然剧烈变化**，变化极快

**颜色边界**就是相邻像素的数值发生跳变的地方，变化速率最高，所以天然就是图像里的**高频信息**。

#### 图片的频域

<img src="assets/image-20260412174001566.png" alt="image-20260412174001566" style="zoom: 50%;" />

- 下边是图片经过**傅里叶变换（Fourier Transform）后得到的频域（频率域）**，也可称之为**频谱域（傅里叶域 / 空间频域）**，在信号处理语境中也常直接称其为**频谱（傅里叶频谱 / 空间频谱）**。

# Lecture3课程大佬笔记

：[GAMES101 Lecture 3 Transformation | Doraemonzzz](https://doraemonzzz.com/2022/09/12/2022-9-12-GAMES101-Lecture-3-Transformation/)

# Lecture4课程大佬笔记

[GAMES101 Lecture 4 Transformation Cont | Doraemonzzz](https://doraemonzzz.com/2022/09/14/2022-9-14-GAMES101-Lecture-4-Transformation-Cont/)

# Lecture7课程大佬笔记

：[GAMES101 Lecture 7 Shading 1 (Illumination Shading and Graphics Pipeline) | Doraemonzzz](https://doraemonzzz.com/2022/10/11/2022-10-11-GAMES101-Lecture-7-Shading-1-(Illumination-Shading-and-Graphics-Pipeline)/)

# Lecture8课程大佬笔记

：[GAMES102 Lecture 8 Shading 2 (Illumination Shading and Graphics Pipeline) | Doraemonzzz](https://doraemonzzz.com/2022/10/12/2022-10-12-GAMES101-Lecture-8-Shading-2-(Illumination-Shading-and-Graphics-Pipeline)/)

# Lecture9课程大佬笔记

：[GAMES102 Lecture 9 Shading 3 (Texture Mapping cont) | Doraemonzzz](https://doraemonzzz.com/2022/10/13/2022-10-13-GAMES102-Lecture-9-Shading-3-(Texture-Mapping-cont)/)

有关插值的注意事项，在插值是依靠 某点在该三角形中的重心坐标来完成的，但是三角形在由三位转为二维平面后，三角形内同一个点的重心会发生改变，因此在插值计算三角形内fragment的一些三位空间中具有的属性时（如深度值），应用逆变换，将屏幕坐标投影回去。

什么是重心坐标：

### 1. 基本定义

1、假设三角形的三个顶点为 $A, B, C$，对于平面内任意一点 $P$，都可以表示为这三个顶点的线性组合：

$$P = \lambda_A A + \lambda_B B + \lambda_C C$$

其中系数 $(\lambda_A, \lambda_B, \lambda_C)$ 即为点 $P$ 的重心坐标，且必须满足以下约束条件：

$$\lambda_A + \lambda_B + \lambda_C = 1$$

2、重心坐标最直观的用途是判断点 $P$ 与三角形的关系：

- **在三角形内部**：所有的系数都满足 $0 < \lambda_i < 1$。
- **在顶点上**：其中一个系数为 $1$，其余为 $0$。例如顶点 $A$ 的坐标为 $(1, 0, 0)$。
- **在边上**：其中一个系数为 $0$。例如点在边 $BC$ 上，则 $\lambda_A = 0$。
- **在三角形外部**：至少有一个系数小于 $0$。

# Lecture10课程大佬笔记

[GAMES102 Lecture 10 Geometry 1 (Introduction) | Doraemonzzz](https://doraemonzzz.com/2022/10/16/2022-10-16-GAMES102-Lecture-10-Geometry-1-(Introduction)/)

#### 隐示表示方法：

##### 函数表示

- 最常见的就是使用函数表示，如f(x,y,z)=x2+y2+z2-1,当该函数为0时，就表示一个几何
- 优点：可以很方便的计算出某一点是否在几何上
- 缺点：表示的形状不直观

##### CSG

使用多个基础模型进行合、并、差来表示出一个复杂模型

<img src="assets/image-20260422214308986.png" alt="image-20260422214308986" style="zoom:67%;" />

##### 距离函数表示

- 怎么理解距离函数？

  以往都是通过函数是描述的几何表面的点与空间的关系，而距离函数描述的是空间中的所有点和该几何表面的关系。

  <img src="assets/image-20260422220715823.png" alt="image-20260422220715823" style="zoom:50%;" />

<img src="assets/image-20260422220347523.png" alt="image-20260422220347523" style="zoom: 50%;" />

##### 水平集：

一种距离函数的表示方法

![image-20260422221442893](assets/image-20260422221442893.png)

#### 显示表示：

- 如图所示，使用uv来表示和空间中x，y，z的关系，这显示表示的一种。

- 这同样也是2D到3D映射的一种方式，因为Uv很显然是一个平面区域

- 优缺点正好与以上相反。<img src="assets/image-20260422213923925.png" alt="image-20260422213923925" style="zoom:67%;" />

<img src="assets/image-20260422213043252.png" alt="image-20260422213043252" style="zoom:67%;" />

# Lecture11课程

大佬笔记：[GAMES102 Lecture 11 Geometry 2 (Curves and Surfaces) | Doraemonzzz](https://doraemonzzz.com/2022/10/18/2022-10-18-GAMES102-Lecture-11-Geometry-2-(Curves-and-Surfaces)/)

## 这一讲介绍的内容：

- 显式表示
- 曲线
  - 贝塞尔曲线
  - De Casteljau算法
  - B样条等
- 曲面
  - 贝塞尔曲面
  - 三角形和四边形
  - 细分、简化、正则化

## 计算机图形学中的显式表示

### 点云

- 点云是最简单的表示方法：点列表；
- 轻松表示任何类型的几何图形；
- 适用于大型数据集（>>1 点/像素）；
- 经常转换成多边形网格；
- 难以在采样不足的区域中绘制；

<img src="https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture11/01.jpg" alt="img" style="zoom:67%;" />

### 多边形网格

- 存储顶点和多边形（通常是三角形或四边形）；
- 更容易进行处理/模拟，自适应采样；
- 更复杂的数据结构；
- 也许是图形学中最常见的表示；

[<img src="https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture11/02.jpg" alt="img" style="zoom: 67%;" />](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture11/02.jpg)

## 曲线

曲线主要讨论的是如何找到一条光滑曲线经过多个点，我们首先来回顾贝塞尔曲线。

### 贝塞尔曲线

经过四个点的贝塞尔曲线如下：

[![img](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture11/03.jpg)](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture11/03.jpg)

在P0处的切线为3(P1-P0),在p3处的切线为3(P3-P2),具体如何构造见后续讨论,这里先假设贝塞尔曲线可以描述
为x(t),t∈[0,1]。

#### de Casteljau算法

de Casteljau算法是一个递归算法,以4个点为例,首先对(b0,b1)按比例t进行插值,然后同样对(b1,b2),(b2,b3)按比例t
进行插值,这样会得到三个点,然后继续应用该算法即可,可视化的结果如下:

其中上标表示**第几次迭代**，下表表示在**当前迭代中，这个点的序号**

<img src="assets/image-20260425205246206.png" alt="image-20260425205246206" style="zoom:67%;" />
<img src="assets/image-20260425205013348.png" alt="image-20260425205013348" style="zoom:50%;" />

#### 贝塞尔曲线的性质

仿射变换 = 线性变换 + 平移公式：

x′=Ax+b

- Ax：**线性变换**（旋转、缩放、错切、翻转）
- +b：**平移**

<img src="assets/image-20260425211028542.png" alt="image-20260425211028542" style="zoom: 67%;" />

其中凸包的就是能抱住指定数量的几何形体的多边形。

### 分段贝塞尔曲线

如果控制点太多，那么曲线很难控制：

![img](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture11/06.jpg)

相反，更好的方式是连接许多低阶贝塞尔曲线，分段三次贝塞尔曲线是最常用的技术，保证每段使用四个控制点，如下是五段组成的一个曲线

![img](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture11/07.jpg)

这里比较重要的问题是如何保证连起来的曲线的连续性，假设有两个贝塞尔曲线：

那么C^0^连续是a~n~=b^0^(端点相同)

![img](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture11/10.jpg)

那么C^1^连续是a~n~=b^0^=1/2(a~n-1~+b~1~)(端点切线相同)，也就是导数连续，还有C^2^连续，也就是二阶导连续
![img](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture11/09.jpg)

### 其他曲线

#### 样条

- 通过一组给定的点并且C^i^连续的曲线；
- 简而言之，一条受控制的曲线；

#### B-样条

- Basic-样条的缩写；
- 需要比贝塞尔曲线更多的信息；
- 满足贝塞尔曲线的所有重要属性（即超集）；
  - 比贝塞尔曲线更容易控制；

#### 其他

- 实际中还有更多的曲线，例如NURBS，这门课程不会介绍，需要可以参考：https://www.bilibili.com/video/av66548502/?from=search&seid=65256805876131485

## 曲面

### 贝塞尔曲面

将贝塞尔曲线推广到曲面：
<img src="https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture11/11.jpg" alt="img" style="zoom:50%;" />

认为网格有四行，每行上都有四个控制点

<img src="assets/image-20260425214003382.png" alt="image-20260425214003382" style="zoom: 50%;" />

然后得到四个曲线

<img src="assets/image-20260425214022719.png" alt="image-20260425214022719" style="zoom: 50%;" />

每个曲线上，在不同的时间t都会有不同的位置，然后再取这四条曲线上的X(t),Y(t),Z(t),W(t)作为四个控制点，然后就能再画出蓝色的线，这样就可以得到曲面了

<img src="assets/image-20260425214414355.png" alt="image-20260425214414355" style="zoom: 50%;" />

<img src="assets/image-20260425214459151.png" alt="image-20260425214459151" style="zoom: 50%;" />

# Lecture12课程

大佬笔记：[GAMES102 Lecture 12 Geometry 3 | Doraemonzzz](https://doraemonzzz.com/2022/10/19/2022-10-19-GAMES102-Lecture-12-Geometry-3/)

网格操作中的几何处理部分：

- 网格细分；
- 网格简化；
- 网格正则化；

网格细分是指上采样，即增加分辨率：

<img src="https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/01.jpg" alt="img" style="zoom: 80%;" />

网格简化是指下采样，即降低分别率，并且尽量保持形状：

<img src="https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/02.jpg" alt="img" style="zoom: 80%;" />

网格正则化（使用相同的三角形，修改样本分布以提高质量）：

<img src="https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/03.jpg" alt="img" style="zoom: 80%;" />

## 网格细分

### Loop细分

Loop细分是三角形网格的常用细分规则：

1. 创建更多的三角形（顶点）；
2. 调整位置；

例子：

<img src="https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/04.jpg" alt="img" style="zoom:80%;" />

- 将每个三角形一分为四；

<img src="https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/05.jpg" alt="img" style="zoom:80%;" />

#### 更新

- 对于新顶点，更新策略为：<img src="assets/image-20260427201535965.png" alt="image-20260427201535965" style="zoom: 67%;" />

![img](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/07.jpg)

- 对于旧顶点（例如此处的6度顶点）：其中n为点的度（也就是连了几条边），

<img src="assets/image-20260427201624718.png" alt="image-20260427201624718" style="zoom: 50%;" />

Loop只能对三角形做细分，更一般的情景只能用其他算法

### Catmull-Clark细分（一般网格）

首先给出两个定义：

- 非四边形面；
- 奇异点：度不为4的点；

例如对于下图：

- 三角形标记的区域是非四边形面，即有2个非四边形面；

- 紫色的点是奇异点，即有2个奇异点；

  <img src="https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/10.jpg" alt="img" style="zoom: 80%;" />

每次细分步骤：

- 在每个面上添加顶点；
- 在每条边上添加中点；
- 连接所有新顶点；

然后就变成了如下效果：

<img src="https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/11.jpg" alt="img" style="zoom:80%;" />

那么一次细分后：

- 有多少个奇异点？
  - 4个奇异点；
- 有多少个非四边形面？
  - 无；

总结后不难发现：

- 一次细分后会消除所有非四边形面；
- 每个非四边形面都会增加一个奇异点；

再细分后的结果：

<img src="assets/image-20260427205840612.png" alt="image-20260427205840612" style="zoom: 67%;" />
<img src="assets/image-20260427205854772.png" alt="image-20260427205854772" style="zoom: 67%;" />

#### 更新

以四边形面为例，整体更新规则为如下。

更新将点分为几种方式：

- 面中的点
- 新增的边上的点
- 原来的点

<img src="assets/image-20260427210353179.png" alt="image-20260427210353179" style="zoom:67%;" />

## 网格简化

网格简化的目标是在保持整体形状的同时减少网格元素的数量，对于下图，如果在很远处观察3000个三角形的结果和30000个三角形的结果几乎相同：

[![img](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/18.jpg)](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/18.jpg)



那么具体该如何操作呢？一个思路是边坍缩，将边换成一个顶点，然后重新连接：

[![img](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/19.jpg)](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/19.jpg)



那么现在的问题就是该选择哪条边？以下图为例：

[![img](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/20.jpg)](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/20.jpg)



假设我们需要把上图中的3个点变成1个点，一个方式是求平均值，即得到上图，这样做的问题是，化简后的三角形永远无法覆盖原来的多边形。

为了解决这点，引入了二次误差度量，我们希望：

- 新顶点到原三角形平面的距离平方和（L2 距离）最小；

  <img src="assets/image-20260427212126268.png" alt="image-20260427212126268" style="zoom: 80%;" />

根据二次度量误差，我们可以使用如下贪心算法进行边坍缩。

### 算法

- 对于每条边，计算二次误差度量；
- while True:
  - 找到二次度量误差最小的边；
  - 坍缩这条边，并且更新和边顶点相连的边；
  - 如果条件满足，则退出循环；

该算法需要使用优先队列。

## 阴影映射（贴图）

- 阴影映射是图像空间算法：
  - 在阴影计算期间不需要了解场景的几何形状；
  - 必须处理走样；
  - 只能处理点光源，阴影有明显的边界（也就是硬阴影）；
- 关键思想：
- 不在阴影中的点必须同时被光和相机看到；

基于该思想，介绍如下算法。

### 算法

基于之前的思想，算法即为从光源和眼睛处分别看两次物体，计算深度。

#### Pass 1: 从光源看向场景

第一步先从在光源处放一个虚拟的摄像机，判断哪些物体可以看到，即计算深度图：

<img src="assets/image-20260427220136105.png" alt="image-20260427220136105" style="zoom:67%;" />

#### Pass 2A: 从眼睛看向场景

第二步在眼睛处放一个摄像机，判断哪些物体可以看到，即计算深度1：

#### Pass 2B: 从眼睛看向场景

对于摄像机看得到的点，计算该点到光源的深度2，如果深度1=深度2，则表示该点不在阴影中，可以从下图中理解这点：

<img src="assets/image-20260427220213807.png" alt="image-20260427220213807" style="zoom:67%;" />

### 可视化阴影贴图

[![img](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/26.jpg)](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/26.jpg)



### 阴影映射的一些问题

- 硬阴影（仅限点光源）；
- 质量取决于阴影贴图分辨率
  （基于图像的技术的普遍问题）；
- 涉及浮点深度值的相等比较；
  - 浮点数的相等判断很困难；

### 硬阴影 vs 软阴影

区别：

[![img](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/27.jpg)](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/27.jpg)



硬阴影边缘非常锐利，软阴影边缘过渡很平滑。为了解释产生软阴影的原因，需要介绍两个概念:

- 本影：完全看不到光源；
- 半影：部分看到光源；

软阴影就是半影，以日食图为例：

[![img](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/28.jpg)](https://raw.githubusercontent.com/Doraemonzzz/md-photo/master/GAMES101/lecture12/28.jpg)



黑色区域即为本影区域，灰色部分为半影区域。

# Lecture13课程-光线追踪1

大佬笔记：[GAMES102 Lecture 13 Ray Tracing 1 (Whitted-Style Ray Tracing) | Doraemonzzz](https://doraemonzzz.com/2022/10/20/2022-10-20-GAMES102-Lecture-13-Ray-Tracing-1/)

## 为什么需要光线追踪？

- 光栅化无法很好地处理全局效果：
  - （软）阴影；
  - 光线反射多次；
  - 光栅化速度很快，但质量相对较低；
  - 光线追踪很准确，但速度很慢；
    - 光栅化：实时；
    - 光线追踪：离线；
    - 大约10K CPU核心小时在产品中渲染一帧；

## 基本光线追踪算法

### 光线

关于光线的三个想法（图形学中的基本假设）：

1. 光以直线传播（虽然这是错误的）；
2. 光线交叉时不会相互“碰撞”
   （虽然这仍然是错误的）；
3. 光线从光源传播到眼睛（可逆性，也可以理解为光线从眼角传播到光源）；

### 光线投射

基本流程：

1. 从眼睛的位置对每像素投射一条射线来生成图像；
2. 通过（从图像）向灯光发送光线来检查阴影；

这里有几个基本假设：

- 假设眼睛是一个点；
- 光源是点光源；

#### 产生eye ray

结合下图进行讲解：

1. 首先从眼睛出发一个光线，穿过pixel，指向物体；
2. 找到光线和场景内最近的物体的交点（因为该交点会遮挡后续交点）；
3. 从该交点向光源连线；
4. 根据入射，出射，法线方向计算着色；

注意到该方法认为光线只弹射一次，所以效果和光栅化产不多，为了解决这点，需要引入Recurisive (Whitted-Style)光线追踪，效果为：

<img src="assets/image-20260510153117225.png" alt="image-20260510153117225" style="zoom:50%;" />

## Recurisive光线追踪

依然考虑光线投射。当光打到玻璃球上，会发生反射和折射，折射光线会再次发生反射和折射，这个过程会发生无限多次，我们在每个弹射点计算着色结果，最后将其累加到像素上：

<img src="assets/image-20260510153817192.png" alt="image-20260510153817192" style="zoom:50%;" />

这来再对光线进行分类：

- primary ray：从眼角直接发射的光线；
- secondary ray：弹射后的光线；
- shadow rays：向光源连接的光线；

上述是整体思路，下面介绍该算法的细节，从光线和表面交点开始。

### 光线-表面交点

#### 光线方程

光线是一条射线，由起点和方向定义：o为起点，d为方向，因为是射线，所以t为如下的范围
![image-20260510154206542](assets/image-20260510154206542.png)

#### 光线和球面的交点

<img src="assets/image-20260510155314323.png" alt="image-20260510155314323" style="zoom:67%;" />

#### 光线和显式平面的交点

<img src="assets/image-20260510155631169.png" alt="image-20260510155631169" style="zoom: 67%;" />

#### 光线和三角形面的交点

为什么要讨论光线和三角形的交点？

- 渲染：可见性，阴影，灯光 ；
- 几何：光线内部/外部测试；
  - 对于封闭的曲面，如果一个射线和该曲面有奇数个交点，则在曲面内，否则在曲面外；

如何计算？
让我们分解一下：

- 简单的想法：只需将射线与每个三角形相交；
- 简单但缓慢（如何加速？）；
- 注意：可以有0或1个交点
  （忽略多个交点情形）；

#### 光线和三角形的交点

注意到三角形在某个平面内，所以将该问题分解为两个步骤：

- 求解光线和平面的交点；
- 判断交点是否在三角形内；

<img src="assets/image-20260510160407873.png" alt="image-20260510160407873" style="zoom:67%;" />

##### 平面方程

通过一个法线和一个点来定义平面

<img src="assets/image-20260510160432722.png" alt="image-20260510160432722" style="zoom:67%;" />

<img src="assets/image-20260510162019394.png" alt="image-20260510162019394" style="zoom:67%;" />

<img src="assets/image-20260510162052969.png" alt="image-20260510162052969" style="zoom:67%;" />

### 加速光线和表面交点的计算

#### 光线追踪——性能挑战

简单的光线场景相交

- 详尽地测试每个三角形的光线交点；
- 找到最近的命中（即最小）
  ；

问题：

- 朴素算法 = #pixels ⨉ #traingles (⨉ #bounces)
- 非常慢！

为了一般性，我们稍后使用术语对象而不是三角形（但不一定表示整个对象）

#### 包围盒

避免交点的快速方法，用简单的体积包围复杂的对象：

- 对象完全包含在盒中；
- 如果光线不和盒相交，光线就不会和对象相交；
- 所以首先测试BVol，然后测试对象是否相交；

图示：使用一个简单图形将复杂图形完全包围
<img src="assets/image-20260510163355328.png" alt="image-20260510163355328" style="zoom: 67%;" />

那么怎么计算光线与盒子的交点呢？

#### 光线与盒子的交点

- 长方体的理解：box是3对平行面形成的交集；上下、左右、前后平行面
- 具体来说：
  我们经常使用Axis-Aligned Bounding Box (AABB) (轴对齐包围盒)
  ，即BB的任何一侧都沿x、y或z轴；

<img src="assets/image-20260510163519093.png" alt="image-20260510163519093" style="zoom:67%;" />

所以那就需要计算光线与平行面的交点了。

#### 光线和Axis-Aligned Box的交点

1、计算与平行面的交点，并取tmin/tmax区间的交集（以2D为例）：

<img src="assets/image-20260510163707954.png" alt="image-20260510163707954" style="zoom:67%;" />

求出光线关于x平面和y平面的进入和离开的时间，对两次求得的区间求交集。

2、对于3D盒子 = 三对无限大的平板，关键思想为：

- 光线只有在进入所有成对的平板时才会进入盒子；
- 只要光线离开任何一对平板，光线就会离开盒子；
- 所以对于每一对平板，计算tmin和tmax（负数也ok）
- tenter = max（tmin），texit = min（tmax）；

那么有三种情况：
<img src="assets/image-20260510164551916.png" alt="image-20260510164551916" style="zoom:67%;" />

# Lecture14课程-光线追踪2

本讲内容：

- 如何使用AABB加速光线追踪的计算过程，即如何加速和物体求交；
  - 均匀格子；
  - 空间划分；
- 辐射度量学；

## 基本思路

- 对于光线和物体求交的过程；
- 我们先考虑光线和物体包围盒求交；
  - 如果和包围盒有交点，即和物体求交；

那么我们该如何判断是否与包围盒有交点呢？

## 均匀空间划分（格子）

### 预处理

对于空间中的物体，首先找到包围盒，然后将盒子划分为格子，最后判定哪些格子中有物体表面（下图中标记为灰色）：
<img src="assets/image-20260510172342265.png" alt="image-20260510172342265" style="zoom:67%;" />

### 光线场景相交

有了之前的准备工作，可以介绍光线和场景的相交：

- 光线穿按顺序穿过网；
- 对于每个格子：
  - 测试与在该格子内所有物体的是否相交；

<img src="assets/image-20260510172544517.png" alt="image-20260510172544517" style="zoom:67%;" />

这里有个问题，就是如何高效的判断光线和哪个格子相交，老师给出的方法如下：

- 假设已经和格子a相交，根据光线的方向检查和a周围的格子是否相交，然后找到距离最近的格子；
  - 这也是光栅化一条线的方法；

这里的整体思路是尽量多做光线和盒子的求交，减少和物体的求交，那么加速效果如何呢？这和格子的分辨率有关。

格子分辨率太大或者太小都不好，于是：
<img src="assets/image-20260510173155503.png" alt="image-20260510173155503" style="zoom:67%;" />

### 小结

- 格子法可以一定程度上加速；

- 但问题是，如果物体分布不均匀，则会浪费很多计算量（比如一个空旷的足球场上，中间有一个足球，这样完全没必要那么密集的格子）；

  所以就引入了一个缓解方式是非均匀划分；

## 非均匀空间划分

非均匀空间划分是指格子大小不同的划分：<img src="assets/image-20260510173355675.png" alt="image-20260510173355675" style="zoom:67%;" />

说明：

- Oct-Tree
  - 八叉树，将空间划分为8份，并且会依据实际划分情况来决定是否继续精细划分；
  - 平面内为4份；
  - 对于n维空间，需要划分为2^n^份，这样当维度增加，划分的工作了太大；
- KD-Tree
  - 对Oct-Tree的改进，每次只对某个维度（平面）进行划分；
  - 选择划分的维度有一定技巧；
- BSP-Tree
  - Oct-Tree的改进，每次对某个方向进行划分；
  - 但是计算不方便；

### KD-Tree划分

这里介绍KD-Tree的例子。

第一次沿竖直方向划分：
<img src="assets/image-20260510205502135.png" alt="image-20260510205502135" style="zoom:67%;" />

第二次沿水平方向划分及最终结果：

<img src="assets/image-20260510205555978.png" alt="image-20260510205555978" style="zoom:67%;" /><img src="assets/image-20260510205452533.png" alt="image-20260510205452533" style="zoom:67%;" />

这样划分构成了一棵树：

- 内部节点存储
  - 分割轴：x轴、y轴或z轴
  - 分割位置：分割平面沿轴的坐标
  - 子节点：指向子节点的指针
  - 内部节点不存储物体
- 叶节点存储
  - 物体列表

### 遍历KD-Tree

现在考虑如何遍历KD-Tree。从树的顶端开始

第一步发现和节点A有交点：
<img src="assets/image-20260510205819516.png" alt="image-20260510205819516" style="zoom: 67%;" />

然后判断和A的子节点是否有交点，直到遍历到叶子节点：
<img src="assets/image-20260510205947782.png" alt="image-20260510205947782" style="zoom:67%;" />

以此类推，继续进行上述步骤即可：
<img src="assets/image-20260510210040456.png" alt="image-20260510210040456" style="zoom:80%;" />

### 小结

对于KD-Tree：

- 是对空间的划分

- 如果节点为叶节点：
  - 则判断和叶节点中的物体是否有交点；
- 如果节点不是叶节点：
  - 如果和节点的包围盒有交点，则判断和其子节点是否有交点；

### 问题

- 对于KD-Tree，很难判断包围盒和空间中的三角形是否有交集，这也是KD-Tree的弱点；
- 另一个问题是，一个物体可能存在于多个叶节点中；

如何解决这些问题，需要介绍BVH。

## Bounding Volume Hierarchy (BVH)

BVH的思路很简单：

- 不从空间划分；
- 从物体划分；

### 例子

第一步还是引入一个包围盒：
<img src="assets/image-20260510213254551.png" alt="image-20260510213254551" style="zoom:67%;" />

第二步将物体划分为两部分，然后分别求出包围盒：
<img src="assets/image-20260510213321351.png" alt="image-20260510213321351" style="zoom:67%;" />

以此类推：
<img src="assets/image-20260510213347454.png" alt="image-20260510213347454" style="zoom:67%;" />

### 小结

算法流程：

- 查找边界框；
- 递归地将物体集拆分为两个子集；
- 重新计算子集的边界框；
- 必要时停止；
- 在每个叶节点中存储对象；

### 构造BVH

如何划分节点？

- 选择要拆分的维度；
- 启发式#1：始终选择节点中的最长轴；
  - 划分后的长度相同；
- 启发式#2：在中间对象位置拆分节点；
  - 划分后的数量相同，这样能保证最小深度

终止标准？

- 启发式：当节点包含少量元素时停止
  （例如 5 个）；

了解一下快速选择算法，o（n）时间内找到一组无序数中的第i大的数。

### BVH使用的数据结构

内部节点存储

- 边界框；
- Children：指向子节点的指针；

叶节点存储

- 边界框；
- 对象列表；

节点表示场景中的物体集合

- 子树中的所有对象；

## 空间划分VS物体划分

- 空间划分（例如KD-tree）
  - 将空间划分为不重叠的区域；
  - 一个对象可以包含在多个区域中；
- 对象划分（例如BVH）
  - 将物体集划分为不相交的子集；
  - 每个集合的边界框可能在空间上重叠；

<img src="assets/image-20260510215952652.png" alt="image-20260510215952652" style="zoom:67%;" />

## 辐射度量学

## 动机

观察：

- 在作业3中，我们实现了Blinn-Phong模型；
- 光强度I为10；
- 但10是什么？

另一方面：

- Blinn-Phong模型很多假设不正确；

要回答，解决这些问题，就需要学习辐射度量学。

## 简介

辐射度量学测量系统和物体的照明，准确度量光的空间特性：

- 新术语：Radiant flux, intensity, irradiance, radiance；

辐射度量在物理上准确地定义光照。

辐射度量学中的几个基本概念：

- Radiant Energy：是电磁辐射的能量，以焦耳为单位，用如下符号表示：
  <img src="assets/image-20260510220203641.png" alt="image-20260510220203641" style="zoom:67%;" />

- **辐射通量 (Radiant Flux, $\Phi$)**：（power）光源每秒发出的总能量（单位：瓦特 $W$）。
  <img src="assets/image-20260510220220426.png" alt="image-20260510220220426" style="zoom:67%;" />

- **辐射强度 (Radiant Intensity, $I$)**：Radiant Intensity是点光源发出的每单位立体角的功率：
  <img src="assets/image-20260510220721540.png" alt="image-20260510220721540" style="zoom:67%;" />

圆上的角度为2Π，球为4Π。所以辐射强度就是辐射通量/4Π或2Π

- **辐照度 (Irradiance, $E$)**：单位面积的表面接收到的光通量（这就是为什么靠近光源的物体更亮）。

- **辐射率 (Radiance, $L$)**：这是**最重要**的一个量。它描述了在某一方向上、单位投影面积、单位立体角内的光能。**摄像机像素记录的本质就是 Radiance。**也就是单位平面上忘某个方向辐射出的单位立体角内的光能



# Lecture15课程-光线追踪3

## 1. 渲染方程 (The Rendering Equation)

- **Why (背景与初衷)**：Whitted-Style 光线追踪虽然能处理反射和折射，但它对漫反射的处理过于简化（只计算一次直接光照），且无法处理“颜色透射（Color Bleeding）”或复杂的全局光照。我们需要一个在物理上完全正确的模型来统一描述光能在场景中的传输。
- **How (实现思路)**：将点的出射辐射度（Radiance）视为两部分之和：点自身发出的光，以及对半球范围内所有入射光线进行反射后的贡献总和。
- **What (实现细节)**：
  $$L_o(p, \omega_o) = L_e(p, \omega_o) + \int_{\Omega^+} L_i(p, \omega_i) f_r(p, \omega_i, \omega_o) \cos\theta_i d\omega_i$$
  - **$L_o$ (Outgoing Radiance)**：从点 $p$ 沿 $\omega_o$ 方向发出的光。
  - **$L_e$ (Emissive Radiance)**：物体自身的发光量。
  - **$f_r$ (BRDF)**：决定了光线打到点 $p$ 后如何分布，是入射强度与出射强度的比例。
  - **$\cos\theta_i$**：入射光与法线的夹角余弦，体现了 Lambert's Cosine Law。
  - **数学本质**：这是一个**二类 Fredholm 积分方程**，意味着 $L$ 同时出现在等号两边，可以通过算子（Operator）形式表示为 $L = E + KL$。

## 2. 蒙特卡洛积分 (Monte Carlo Integration)

- **Why (背景与初衷)**：渲染方程包含一个复杂的半球积分，在复杂的场景下无法求出解析解（Analytical Solution）。为了计算这个积分，我们需要一种通用的数值近似方法。
- **How (实现思路)**：通过在积分域内随机采样，计算样本点的函数值，并对其加权平均来近似整个积分的值。采样点越多，结果越接近真实值。
- **What (实现细节)**：
  $$\int f(x)dx \approx \frac{1}{N} \sum_{i=1}^{N} \frac{f(x_i)}{p(x_i)}$$
  - **无偏估计 (Unbiased)**：采样平均值的期望等于积分的真实值。
  - **收敛速度**：误差随样本数 $N$ 的增加以 $O(1/\sqrt{N})$ 速度下降。
  - **PDF**：概率密度函数。如果采样点在积分域内是均匀分布的，则 $p(x) = 1/(b-a)$。

## 3. 路径追踪 (Path Tracing)

- **Why (背景与初衷)**：Whitted-Style 会产生“光线爆炸”（每次弹射分裂出多条光线），计算量呈指数增长。我们需要一种计算效率可控且物理正确的方法。
- **How (实现思路)**：将渲染方程与蒙特卡洛积分结合。为了防止光线爆炸，每次弹射只随机选择**一个**方向（N=1）。为了解决无限递归问题，引入“俄罗斯轮盘赌”机制。
- **What (实现细节)**：
  - **1. 算法逻辑（核心伪代码）**：
    ```
    shade(p, wo):
        # 1. 贡献自光源 (Direct Illumination)
        L_dir = 采样光源(p, wo) 
        # 2. 贡献自其他物体 (Indirect Illumination)
        L_indir = 0
        Test Russian Roulette (P_RR)
        if Success:
            wi = sample(Hemisphere)
            L_indir = shade(q, -wi) * fr * cos / p(wi) / P_RR
        return L_dir + L_indir
    ```
  - **2. 俄罗斯轮盘赌 (RR)**：设定一个生存概率 $P$。
    - 如果随机数 $rand < P$，则继续追踪，结果需除以 $P$ 以保证期望不变。
    - 否则停止追踪。
  - **3. 光源采样 (Sampling Light Source)**：为了提高效率，直接在光源表面面积 $A$ 上采样，而不是在半球立体角 $\omega$ 上盲目采样。需要进行变量替换：
    $$d\omega = \frac{dA \cos\theta'}{|x'-p|^2}$$
    由此将积分域从半球转向光源表面。
