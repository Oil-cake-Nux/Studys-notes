# 一、渲染路径

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251012172054455.png" alt="image-20251012172054455" style="zoom: 80%;" />

## 前向渲染路径

### 前向渲染路径处理光照的方式

- 前向渲染路径中会将光源分为以下3种处理方式:

  > 1.逐像素处理(需要高等质量处理的光)
  > 2.逐顶点处理(需要中等质量处理的光)
  > 3.球谐函数(SH)处理(需要低等质量处理的光)

球谐函数处理光照的方式是将光照场景投影到球谐函数的空间中,通过一组球谐系数来表示光照。
内存换性能,细节表现效果差(不需要我们自己书写,Unity底层会帮助我们进行处理)

- 一个光源是逐像素、逐顶点还是SH处理主要取决于以下几点

  > 1.渲染模式设置为Not Important(不重要)的灯光始终以
  > 逐顶点或者SH的方式渲染
  > 2.渲染模式设置为Important(重要)的灯光始终是逐像素渲染
  > 3.最亮的平行光总是逐像素渲染
  > 4.如果逐像素光照的灯光数量少于项目质量设置中的
  > Pixel Light Count(像素灯光计数)的数量,那么其余比较亮的
  > 灯光将会被逐像素渲染

  ==注意==:如果灯光渲染模式设置为Auto(自动),Unity会根据灯光的亮度以及与物体的距离自动判断重要性

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251013112836709.png" alt="image-20251013112836709" style="zoom:80%;" />

### 前向渲染路径在哪里进行光照计算

- 对于前向渲染来说,有两种Pass可以用来进行光照处理:

  > 1.Base Pass(基础渲染通道)
  > 渲染物体的主要光照通道,用于处理主要的光照效果
  > 主要用于处理影响该物体的一个高质量光源（平行光）、所有中（逐顶点处理）低质量（SH处理）光源等
  > 可实现的效果:漫反射、高光反射、自发光、阴影、光照纹理等
  > 2.Additional Pass(附加渲染通道)
  > 渲染物体额外的光照通道,用于处理一些附加的光照效果
  > 主要用于处理影响该物体的除平行光以外的其它高质量光源（每个高质量光源都会调用）
  > 每个光源都会执行一次该Pass
  > 可实现的效果:描边、轮廓、辉光等



- 对于一个前向渲染路径下的Unity Shader
  通常会定义一个Base Pass(基础渲染通道)以及一个Additional Pass(附加渲染通道)
  每次渲染时,一个Base Pass仅会执行一次(多个Base Pass情况除外),主要用于渲染环境光或自发光等。
  而一个Additional Pass会根据影响该物体的其他逐像素光源的数量被多次调用,每个逐像素光源都会调用一次Additional Pass ,由于开启了混合,渲染结果会和之前的光照颜色进行混合
  ==注意==:
  1.Base Pass也可以有多个,比如需要双面渲染的情况
  2.Base Pass默认支持阴影,Additional Pass默认不支持
  可以通过添加#pragma multi_compile_fwdadd fullshadows编译指令开启阴影
  3.这些Pass当中我们具体处理光照的方式是由我们自己决定的,使用逐顶点光照还是逐像素光照的计算方式
  都根据我们的具体实现而定,前文提到的逐像素光源只是按照期望处理类型来分的而已

### 前向渲染路径的内置光照变量和函数

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251013124146830.png" alt="image-20251013124146830" style="zoom: 80%;" />

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251013124346581.png" alt="image-20251013124346581" style="zoom:80%;" />

## 顶点照明渲染路径

### 顶点照明渲染路径处理光照的方式

- 顶点照明渲染路径仅仅是前向渲染路径的一个子集，所有它能实现的效果也都能在前向渲染路径中实现
  它对硬件配置要求最少、运算性能最高,但是效果是最差的，它不支持那些逐像素才能得到的效果,比如阴影、法线纹理、高精度高光反射等，它的基本思想就是所有的光都按照逐顶点的方式进行计算的
  在内置渲染管线中,它只会最多记录8个光源的数据,会根据光源类型、强度、距离等因素来决定

### 顶点照明渲染路径在哪里进行光照计算 

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251013140511880.png" alt="image-20251013140511880" style="zoom:80%;" />

### 顶点照明渲染路径的内置光照变量和函数

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251013135736588.png" alt="image-20251013135736588" style="zoom:80%;" />

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251013135845742.png" alt="image-20251013135845742" style="zoom:80%;" />

## 延迟渲染路径

### 延迟渲染路径处理光照的方式

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251013152020723.png" alt="image-20251013152020723" style="zoom:80%;" />

### 延迟渲染路径在哪里进行光照计算

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251013152307380.png" alt="image-20251013152307380" style="zoom:80%;" />

### 延迟渲染路径的内置光照变量和函数

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251013152332468.png" alt="image-20251013152332468" style="zoom:80%;" />

## 各种渲染路径的对比

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251013164316035.png" alt="image-20251013164316035" style="zoom:80%;" />

# 二、多种光源处理

## 如何在shader中判断光源类型

 Unity中提供了三个重要的宏:

>  _DIRECTIONAL_LIGHT:平行光
>  _POINT_LIGHT:点光源
>  _SPOT_LIGHT:聚光灯

 //我们可以使用这些宏配合Unity Shader中的条件编译预处理指令，
 用于在编译时根据一定的条件选择性地包含或排除代码块

```C#
 //#if defined(_DIRECTIONAL_LIGHT)
 //  平行光逻辑
 //#elif defined (_POINT_LIGHT)
 //  点光源逻辑
 //#elif defined (_SPOT_LIGHT)
 //  聚光灯逻辑
 //#else
 //  其他逻辑
 //#endif
```

 //Unity底层会根据该条件编译指令
 //生成成多个 Shader Variants（着色器变体）
 //这些 Variants 变体共享相同的核心代码
 //但根据条件编译的选择会包含不同的代码块

- 什么是Shader variants？

 Shader variants 的基本概念是在编写 shader 时， 通过条件编译指令（#if, #elif, #else, #endif）， 根据不同的配置选项生成多个版本的 shader。
 这些不同版本的 shader 称为 shader variants。

## 光照衰减

### Unity中的光照衰减

> 在unity中光照衰减不是实时通过数学公式计算出来的，为了提升性能，Unity Shader中有一个内置的纹理类型的变量 _LightTexture0，Unity 内部预先就计算好了相关数据 并存入到该纹理中，避免重复计算。
>
> 其中，它的对角线上的纹理颜色值，表明了光源空间中不同位置的点对应的衰减值

### 获取衰减值

直接从_LightTexture0中进行纹理采样后，获得的是rgba颜色数据，因此需要.UNITY_ATTEN_CHANNEL得到衰减值所在的分量

```c#
//直接tex2D
//tex2D(_LightTexture0, 对应纹理uv坐标).UNITY_ATTEN_CHANNEL
```

==注意==:如果光源存在cookie，也就是灯光遮罩,那么衰减查找纹理便是 _LightTextureB0

### 光源空间变换矩阵

- 光源空间即是以光源位置为原点的空间

- 由于我们需要从 _LightTexture0 光照纹理中取出对应的衰减数据
  因此我们需要将顶点位置从世界空间中转换到光源空间中，然后再来从其中取得衰减数据

  我们可以通过矩阵运算将世界空间下的点转换到光源空间下
  mul(unity_WorldToLight, float4(worldPos, 1));

### 点光源衰减计算

==注意==：一般点光源不会添加cookie光照遮罩，因此不用考虑_LightTextureB0的情况

- 1、将顶点从世界空间转换到光源空间

  点光源的光照范围是一个球，因此可以将光照距离看成0~1,

  > ```c
  > float3 lightCoord = mul(unity_WorldToLight, float4(worldPos, 1)).xyz;
  > //lightCoord 是光源坐标系下顶点根据光源的范围range规范化后的坐标(以上公式就已经将其规范化)
  > //规范化后就是0~1
  > ```

- 2、利用该光源空间下归一化的坐标来计算与光源的距离

  ```c#
  fixed atten = tex2D(_LightTexture0, dot(lightCoord, lightCoord).xx).UNITY_ATTEN_CHANNEL;
  ```

  > dot(LightCoord, LightCoord).xx 中
  > dot(LightCoord, LightCoord) 是为了通过点乘得到 结果 x² + y² + z² = 离光源距离 distance²
  > xx是一种特殊写法，目的是构建一个 float2 代表uv坐标
  > 这里的 uv坐标 相当于是 (distance², distance²)

用distance²做uv坐标，而不是distance
 1.为了避免开平方带来性能消耗
  2.采用这种平方衰减更符合现实世界中光照的特性
  因为人眼对亮部不敏感，而对暗部敏感，这样我们就可以将 衰减值的精度 集中在比较远的地方
  distance是0.5时，distance2是0.25，这样LUT查找表中大部分值都会留给比较远的部分

### 聚光灯衰减计算

- 聚光灯自带默认的cookie，因此衰减查找纹理便是 LightTextureB0，此时LightTexture0 存储的是Cookie纹理信息

#### 1.将顶点从世界空间转换到光源空间

```c#
 float4 lightCoord = mul(unity_WorldToLight, float4(i.worldPos, 1));
```

==注意==：

>  这里我们转换后和点光源不同的是
>  点光源只会获取其中的xyz
>  而聚光灯会获取其中的xyzw
> 这是因为在聚光灯光源空间下的w值有特殊含义

#### 2.利用光源空间下的坐标信息

看似复杂的聚光灯光照衰减计算方式其实就是由 “遮罩衰减” 和 “距离衰减” 共同决定的

我们会通过3个步骤去获取聚光灯的衰减信息

```c#
fixed atten = (lightCoord.z > 0) * //第一步
tex2D(_LightTexture0, lightCoord.xy / lightCoord.w + 0.5).w * //第二步
tex2D(_LightTextureB0, dot(lightCoord, lightCoord).rr).UNITY_ATTEN_CHANNEL; //第三步
```

第一步：

>  聚光灯的照射方向即为自身的Z轴方向，当lightCoord.z > 0时，表明lightCoord点在光照射面

第二步：遮罩衰减值

>  tex2D(_LightTexture0, lightCoord.xy / lightCoord.w + 0.5).w 
>
> 首先，受到聚光灯影响的点肯定在聚光灯的锥形照射范围内，我们需要将该点映射到该锥形的圆形底面（该底面与光源空间下的xy平面平行）。
>
> 几何上来讲，聚光灯与该点的连线与底面的交点就是该映射点，那么从数学公式上呢？
>
> 从数学公式上就表示为“lightCoord.xy / lightCoord.w ”，而 lightCoord.w就是聚光灯与该点的线段长度/聚光灯与映射点的线段的长度
>
> 但为什么又“+0.5”呢？，因为在圆形底面上xy的取值为-0.5~0.5，需要归一化，因此加上0.5使xy的取值为0到1。
>
> 这样就得到了遮罩纹理中的uv值

第三步：熟悉的距离衰减值

# 三、阴影

## 阴影的基本原理

### Shadow Mapping技术

前辈Lance Williams（兰斯·威廉姆斯） 在1978年时最早提出了Shadow Mapping （阴影贴图）技术

==注意==：一般情况下，点光源用透视投影，平行光用正交投影

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251014112657689.png" alt="image-20251014112657689" style="zoom:80%;" />

### Unity中如何应用Shadow Mapping技术

> 只需要在Pass中将顶点位置变换到光 源空间下，得到顶点在光源空间下的三维位置信息。然后使用X和 Y分量对阴影映射纹理进行采样，得到阴影纹理中该位置的深度信息。如果阴影纹理中取出的深度值小于该顶点的深度值，那么说 明该顶点位于阴影中。（深度图中值为0~1之间，0最近，1最远），在阴影中的物体进行对应的阴影处理就好了

###  Screen Space Shadow Mapping（SSSM） 技术

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251015160017101.png" alt="image-20251015160017101" style="zoom:80%;" />

优点：传统 Shadow Mapping 需为每个光源单独渲染深度图（Shadow Map），当场景中有多个动态光源时，计算开销会随光源数量线性增长。而 SSSM 基于**屏幕空间的深度信息**（由相机渲染的深度缓冲），只需在屏幕空间中对每个像素进行一次阴影计算，无需为每个光源重复生成深度图。这种方式大幅减少了 GPU 对深度图的存储和采样开销，尤其在**多光源场景**（如复杂的动态光照关卡）中，性能优势更为显著。

| 特性         | 传统 Shadow Mapping                          | Screen Space Shadow Mapping（SSSM）        |
| ------------ | -------------------------------------------- | ------------------------------------------ |
| 性能开销     | 随光源数量线性增长，深度图存储 / 采样开销大  | 仅依赖屏幕空间计算，多光源场景下开销低     |
| 阴影质量     | 易因分辨率不足出现锯齿，软阴影实现复杂       | 与屏幕分辨率绑定，软阴影过渡自然，细节精细 |
| 动态遮挡处理 | 易出现自阴影穿帮，动态物体适配性一般         | 基于屏幕空间深度，动态遮挡判断更精准       |
| 特效兼容性   | 与屏幕空间特效（如 SSR、SSAO）结合需额外适配 | 天然兼容屏幕空间管线，特效整合成本低       |

==注意==：并不是所有设备都支持SSSM技术 在之后编写阴影相关Shader时，Unity内部会帮助我们判断对应平台是否支持 不支持时会默认使用Shadow Mapping处理阴影

### Unity中如何实现阴影

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251014151400908.png" alt="image-20251014151400908" style="zoom:80%;" />

光源与物体需要打开以下设置

> 保证物体能接收其他物体的阴影 —— 网格渲染器组件上勾选 Receive Shadows（接收阴影）
>
> 保证物体向其它物体投射阴影 —— 网格渲染器组件上设置 Cast Shadows（投射阴影）
>
> 保证光源能够生成阴影映射纹理 —— 光源组件上设置 Shadow Type（阴影类型）

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251014151005305.png" alt="image-20251014151005305" style="zoom:80%;" />

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251014151225648.png" alt="image-20251014151225648" style="zoom:80%;" />

#### 物体向其它物体投射阴影

在subshader后加上Fallback "Specular"即可，或者写一个阴影pass

```c#
    //阴影pass,不建议手写，直接使用，Fallback "Specular"
    pass{
        Tags{"LightMode" = "ShadowCaster"}
        CGPROGRAM
        #pragma vertex vert
        #pragma fragment frag
        //该编译指令时告诉Unity编译器生成多个着色器变体
        //  用于支持不同类型的阴影（SM，SSSM等等）
        //  可以确保着色器能够在所有可能的阴影投射模式下正确渲染
        #pragma multi_compile_shadowcaster

        //内置文件，其中包含了关键的阴影计算相关的宏
        #include "UnityCG.cginc"

        struct v2f
        {
            //顶点到片元着色器阴影投射结构体数据宏
            //这个宏定义了一些标准的成员变量
            //这些变量用于在阴影投射路径中传递顶点数据到片元着色器
            V2F_SHADOW_CASTER;
        }

        v2f vert(appdata_base v)
        {
            v2f data;
            //以下宏会自动使用v中的数据进行计算
            //转移阴影投射器法线偏移宏
            //用于在顶点着色器中计算和传递阴影投射所需的变量
            //主要做了
            //2-2-1.将对象空间的顶点位置转换为裁剪空间的位置
            //2-2-2.考虑法线偏移，以减轻阴影失真问题，尤其是在处理自阴影时
            //2-2-3.传递顶点的投影空间位置，用于后续的阴影计算
            TRANSFER_SHADOW_CASTER_NORMALOFFSET(data);
            return data;
        }

        float4 frag(v2f i):SV_Target
        {
            //阴影投射片元宏
            //将深度值写入到阴影映射纹理中
            //我们主要在片元着色器中使用
            SHADOW_CASTER_FRAGMENT(i);
        }
        ENDCG
		}

```

#### 让物体接收阴影

> //该内置文件包含计算阴影是使用的三剑客
> #include "AutoLight.cginc"
>
> 在basepass中，引用内置文件后分别在v2f、顶点着色器函数、片元着色器函数中调用宏三剑客

```c#
//阴影坐标宏，主要用于存储阴影纹理坐标
//该宏在v2f结构体（顶点着色器返回值）中使用
//本质上就是声明了一个用于对阴影纹理进行采样的坐标
//在内部实际上就是声明了一个名为_ShadowCoord的阴影纹理坐标变量
//需要注意的是：
//在使用时 SHADOW_COORDS(2) 传入参数2
//表示需要时下一个可用的插值寄存器的索引值 
SHADOW_COORDS(2)
    
//计算阴影纹理坐标（在内部计算），并将计算值存入v2f中的SHADOW_COORDS中
//TRANSFER_SHADOW    (转移阴影宏)
//该宏在顶点着色器函数中调用，传入对应的v2f结构体对象
//该宏会在内部自己判断应该使用哪种阴影映射技术（SM、SSSM）
//最终的目的就是将顶点进行坐标转换并存储到_ShadowCoord阴影纹理坐标变量中
//需要注意的是：
//1.该宏会在内部使用顶点着色器中传入的结构体
//  该结构体中顶点的命名必须是vertex
//2.该宏会在内部使用顶点着色器的返回结构体
//  其中的顶点位置命名必须是pos
TRANSFER_SHADOW(data);

//得到阴影衰减值
//SHADOW_ATTENUATION (阴影衰减宏)
//该宏在片元着色器中调用，传入对应的v2f结构体对象
//该宏会在内部利用v2f中的 阴影纹理坐标变量(ShadowCoord)对相关纹理进行采样
//将采样得到的深度值进行比较，以计算出一个fixed3的阴影衰减值
//我们只需要使用它返回的结果和 (漫反射+高光反射) 的结果相乘即可
fixed3 ShadowAtten =  SHADOW_ATTENUATION(i);

//最终颜色
fixed3 color = (LamCol+SpeCol) * atten*ShadowAtten +UNITY_LIGHTMODEL_AMBIENT;
```

#### 光照衰减和阴影效果的叠加

前两剑客与上数相同，最后一个宏使用如下,且basepass与addpass相同的处理

```c#
//利用灯光和阴影衰减宏统一进行计算
UNITY_LIGHT_ATTENUATION(atten, i, i.wpos);
fixed3 color = (LamCol+SpeCol) * atten +UNITY_LIGHTMODEL_AMBIENT;
```

### 透明物体阴影

#### 透明度测试物体阴影实现

- 投射阴影

> 使用FallBack的形式投射阴影，FallBack的内容为：Transparent/Cutout/VertexLit
>
> 需要将该物体的Cast Shadows（投射阴影）属性设置为Two Sided（双面）,强制让Unity计算阴影映射纹理时计算所有面的深度信息。

==注意==：
使用该默认Shader计算投射阴影时，需要使用Cutoff属性 和 _Color属性来进行相关计算
，因此我们必须保证我们的Shader当中有名为Cutoff的阈值属性 和 _Color的漫反射颜色属性
，否则无法得到正确阴影结果

- 接收阴影

> //1.编译指令
> //  #pragma multi_compile_fwdbase
> //  用于帮助我们编译所有变体 并且保证衰减相关光照变量能够正确赋值到对应的内置变量中
> //2.包含内置文件
> //  #include "AutoLight.cginc"
> //3.结构体中声明阴影坐标宏
> //  SHADOW_COORDS(n)
> //  n为下一个可用的插值寄存器的索引值（结构体前面有几个TEXCOORD就填几）
> //4.坐标转换宏
> //  TRANSFER_SHADOW(o);
> //5.Unity光照衰减计算宏
> //  UNITY_LIGHT_ATTENUATION(atten, v2f结构体, 顶点世界坐标位置);

#### 透明度混合物体阴影实现

2-1.透明混合Shader想要 投射阴影时
不管你在FallBack中写入哪种自带的半透明混合Shader
都不会有投射阴影的效果，因为深度不会写入

2-2.透明混合Shader想要 接受阴影时
 Unity内置关于阴影接收计算的相关宏，不会计算处理透明混合Shader、混合因子设置为半透明效果(Blend SrcAlpha OneMinusSrcAlpha)的Shader，因为透明混合物体的深度值和遮挡关系无法直接用传统的深度缓冲和阴影贴图来处理 

# 四、高级纹理

## 立方体纹理

### 介绍立方体纹理

- 立方体纹理是什么

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251015210114276.png" alt="image-20251015210114276" style="zoom: 50%;" />

- 立方体纹理的用途

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251015210157272.png" alt="image-20251015210157272" style="zoom: 50%;" />

- 立方体纹理如何采样

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251015210253019.png" alt="image-20251015210253019" style="zoom: 50%;" />

- 立方体纹理的优缺点

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251015210425730.png" alt="image-20251015210425730" style="zoom:50%;" />

### 创建天空盒

- 创建一个材质球，shader选择“Skybox/6 sided”，然后将六个面的纹理传入，然后在如下图所示的地方更换天空盒。
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251015212150458.png" alt="image-20251015212150458" style="zoom:80%;" />
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251015212254126.png" alt="image-20251015212254126" style="zoom:80%;" />

  也可以为Camera单独添加天空盒，使game窗口呈现Camera中天空盒的效果
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251015212513523.png" alt="image-20251015212513523" style="zoom:80%;" />

### 立方体纹理的动态生成

- 通过Unity编辑器拓展的方式来实现生成立方体纹理的效果,代码如下

```c#
public class Lesson74_RenderToCubemap : EditorWindow
{
    private GameObject obj;
    private Cubemap cubemap;
    [MenuItem("立方体纹理动态生成/打开生成窗口")]
    static void Openwindow()
    {
        Lesson74_RenderToCubemap window = EditorWindow.GetWindow<Lesson74_RenderToCubemap>("立方体纹理生成窗口");
        window.Show();
    }

    private void OnGUI()
    {
        GUILayout.Label("关联对应位置对象");
        //用于关联对象的控件
        obj = EditorGUILayout.ObjectField(obj, typeof(GameObject), true) as GameObject;

        GUILayout.Label("关联对应位置对象");
        //关联立方体纹理控件
        cubemap = EditorGUILayout.ObjectField(cubemap, typeof(Cubemap), true) as Cubemap;

        if(GUILayout.Button("生成立方体纹理"))
        {
            if(obj == null || cubemap == null)
            {
                EditorUtility.DisplayDialog("提醒", "请先关联对象与立方体", "确定");
                return;
            }
            //动态生成立方体纹理
            GameObject tmpObj = new GameObject("临时对象");
            tmpObj.transform.position = obj.transform.position;
            Camera camera = tmpObj.AddComponent<Camera>();
            //这是 Unity 相机的内置方法，会让相机同时渲染六个方向（上、下、左、右、前、后）的图像，
            //并将结果写入 cubemap 资源中，完成立方体贴图的生成。
            camera.RenderToCubemap(cubemap);
            DestroyImmediate(tmpObj);
        }
    }
}
```

流程是在传入的“obj"物体的位置创建一个临时物体，为该临时物体添加Camera组件，然后使用camera.RenderToCubemap(cubemap)，让相机同时

渲染六个方向（上、下、左、右、前、后）的图像，并将结果写入 cubemap 资源中，完成立方体贴图的生成。

==注意==:立方体纹理必须打开“Readable”

## 反射与折射

### 反射

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251016154553633.png" alt="image-20251016154553633" style="zoom:80%;" />

==注意==：反射和折射的入射光为相机到表面顶的方向，是视角方向的反方向

- 最终计算方式：

  先使用reflect(世界下单位化入射向量，世界下单位化顶点法线)，计算出反射向量。
  然后CG中提供了内置函数 texCUBE 用于进行立方体纹理采样,texCUBE(立方体纹理,反射方向向量) 便可以得到在立方体纹理中的采样结果

### 折射

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251016214043471.png" alt="image-20251016214043471" style="zoom: 80%;" />

- CG中提供了内置函数 refract 用于进行折射向量的计算，refract(入射方向单位向量, 顶点法线单位向量, 入射介质折射率/射入介质折射率)，
  算出折射向量后，通过texCUBE(立方体纹理,折射方向向量)

### 反射与折射和漫反射阴影的结合

- 总之就是使用计算出的反射角和折射角代入立方体纹理中取出颜色，然后与漫反射光进行一个线性插值取值，再乘上atten。

```c#
//折射
fixed3 CubeColor = texCUBE(_Cube,i.wRefr).rgb * _refractColor.rgb;

UNITY_LIGHT_ATTENUATION(atten,i,i.wPos);

fixed3 Color = UNITY_LIGHTMODEL_AMBIENT.rgb + lerp(LamCol,CubeColor,_RefracAmount)*atten;

//反射
 UNITY_LIGHT_ATTENUATION(atten,i,i.wPos);
 //对立方体纹理利用对应的反射纹理进行采样
 fixed3 CubeCol = texCUBE(_Cube,i.WReflect).rgb * _ReflectColor;
 //CubeCol = CubeCol * _Reflectivity;
 //
 fixed3 Color = UNITY_LIGHTMODEL_AMBIENT.rgb + lerp(LamCol,CubeCol,_Reflectivity)*atten;
```

### 菲涅耳反射

- 什么是菲涅耳反射？
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251017145822501.png" alt="image-20251017145822501" style="zoom:50%;" />

从物理角度来看，世界上所有物体在光线照射下都会遵循菲涅耳反射原理！在实现一些金属感、陶瓷感、玻璃感时效果更好！

- 菲涅耳反射的计算 

  在正常计算反射时，是反射颜色乘以反射率
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251017150929774.png" alt="image-20251017150929774"  />
  在菲涅耳反射中反射率有以下公式计算
  ![image-20251017151042594](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251017151042594.png)

- 菲涅耳反射的实现

```C#
fixed4 frag(v2f i):SV_TARGET
{
    //对立方体纹理利用对应的反射纹理进行采样
    fixed4 CubeCol = texCUBE(_Cube,i.WReflect);

    //利用菲涅耳近似等式计算反射率
    fixed Fresnel = _FresnelScale + (1-_FresnelScale) * pow((1-dot(normalize(i.wViewDir),normalize(i.wNormal))),5);

    return CubeCol*Fresnel;
}
```

效果如下图所示：可以通过改变_FresnelScale来调节反射的程度

![image-20251021164114752](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251021164114752.png)

- 为菲涅耳反射与漫反射、阴影结合后：

```C#
fixed4 frag(v2f i):SV_TARGET
{
    //漫反射
    fixed3 wLightDir = normalize(UnityWorldSpaceLightDir(i.wPos));
    fixed3 LamCol = _Color.rgb * _LightColor0.rgb * max(0,dot(normalize(i.wNormal),wLightDir));
    //高光反射
    //fixed3 ViewDir = normalize(_WorldSpaceCameraPos - i.wPos);
    //fixed3 HalfDir = normalize(ViewDir + wLightDir);
    //fixed3 SpecularCol = _Color.rgb * _spec

    UNITY_LIGHT_ATTENUATION(atten,i,i.wPos);
    //对立方体纹理利用对应的反射纹理进行采样
    fixed3 CubeCol = texCUBE(_Cube,i.WReflect).rgb;

    //菲涅尔反射率的计算
    fixed Fresnel = _FresnelScale + (1-_FresnelScale) * pow(1 - dot(normalize(i.wViewDir),normalize(i.wNormal)),5);
    //CubeCol = CubeCol * _Reflectivity;
    //
    fixed3 Color = UNITY_LIGHTMODEL_AMBIENT.rgb + lerp(LamCol,CubeCol,Fresnel)*atten;
    return fixed4(Color,1);
}
```

效果如下图所示：此时漫反射颜色为白色，会出现白陶瓷样的质感

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251021164329265.png" alt="image-20251021164329265" style="zoom:67%;" />

## 渲染目标纹理

- 渲染目标纹理是什么？

> 渲染目标纹理（Render Target Texture）是一种特殊类型的纹理
>  一般摄像机的渲染结果会输出到颜色缓冲区中，最终渲染到设备屏幕上，让玩家通过屏幕看见游戏画面，而渲染目标纹理允许我们将渲染结果直接写入到某一张纹理中，我们可以利用这个纹理来处理各种特殊效果
> 比如：镜子、玻璃、屏幕后处理、阴影映射等等

在Unity中
渲染目标纹理（Render Target Texture）通常和渲染纹理（Render Texture）可以互换使用，指的相同的概念。
在实际使用中，我们更常听到的是"渲染纹理"这个术语

- 渲染目标纹理与摄像机关联

将渲染纹理拖到摄像机的Target Texture，就意味着两者进行了关联，此时该渲染纹理就是摄像机看到的画面

==注意：从纹理中采样的颜色基本都使用fixed4存储==

### 玻璃效果的实现

- 原理：

  > 使用GrabPass{}来捕获当前屏幕内容，并保存到默认的渲染_GrabTexture纹理中，将标签修改为Tags { "RenderType"="Opaque" "Queue" = "Transparent" }，以后于背景队列、几何队列、透明测试队列渲染，保证GrabPass{}抓捕的屏幕能包含这些信息。然后将GrabPass{}抓捕的处于玻璃后的像素进行反射折射处理，就行了。
  >
  > <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251204140336713.png" alt="image-20251204140336713" style="zoom:50%;" />
  >
  > 

- 新使用的函数

o.grabPos = ComputeGrabScreenPos(o.pos);该内置函数可以用于计算屏幕空间位置，传入顶点的裁剪空间位置 返回一个float4 结果，该float4中的内容分别代表： 

X：屏幕空间X坐标 

Y：屏幕空间Y坐标 

Z：裁剪空间深度值，一般表示顶点距离摄像机的相对深度 

W：裁剪空间的W分量，通常用于透视除法 即X或Y/W 后X或Y的范围将在0~1之间

## 程序纹理

- 程序纹理就是使用程序生成的纹理，有两种生成方式：

  1.通过C#脚本生成纹理后传递给Shader
  2.直接在Shader代码中自定义逻辑生成纹理

- 优点：
  1.由于是动态生成，不需要存储大文件，可以在运行时生成任意分辨率的纹理
  2.可以根据需求调整自定义参数，实时的更改纹理外观
  3.通过适当的函数设计，可以生成无缝平铺的纹理

### C#脚本动态生成程序纹理

- 总体流程就是先创建一个纹理，然后使用tex2D.SetPixel(x, y, color1);函数来在纹理的x，y坐标处指定颜色
  然后使用renderer.sharedMaterial.mainTexture = tex2D;来指定该纹理到该脚本所挂在的对象的材质上

```c#
using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class Lesson88_new : MonoBehaviour
{
    //棋盘格的宽高
    public int textureWidth = 256;
    public int textureHeight = 256;

    //国际象棋棋盘格的行列数
    public int tileCount = 8;

    //棋盘格的两种颜色
    public Color color1 = Color.white;
    public Color color2 = Color.black;

    //private Renderer
    // Start is called before the first frame update
    void Start()
    {
        UpdateTexture();
    }

    // Update is called once per frame
    public void UpdateTexture()
    {
        //声明一个2d纹理
        Texture2D tex2D = new Texture2D(textureWidth, textureHeight);
        for(int y=0;y< textureHeight; y++)
        {
            for(int x=0;x< textureWidth; x++)
            {
                //每个格子的宽高都为32
                if ((x / (textureWidth / tileCount)) % 2 == (y / (textureWidth / tileCount)) % 2)
                    tex2D.SetPixel(x, y, color1);
                else
                    tex2D.SetPixel(x, y, color2);
            }
        }
        //应用像色颜色
        tex2D.Apply();

        Renderer renderer = this.GetComponent<Renderer>();
        if(renderer != null)
        {
            //得到渲染器组件中的材质球  并且修改他的主纹理
            renderer.sharedMaterial.mainTexture = tex2D;
        }
    }
}
```

### Shader脚本动态生成程序纹理

- 先使用棋盘的行列数_TileCount来缩放uv坐标，然后根据奇偶来判断颜色
- floor(uv)；对uv进行向下取整

```c#
Properties
{
    //棋盘格行列数
    _TileCount("TileCount" , Float) = 8
    _Color1("Color1" , Color) = (1,1,1,1)
    _Color2("Color2", Color) = (0,0,0,0)
}
.....
v2f vert (appdata_base v)
{
    v2f o;
    o.vertex = UnityObjectToClipPos(v.vertex);
    o.uv = v.texcoord;
    return o;
}
 
fixed4 frag (v2f i) : SV_Target
{
    //先对UV坐标轴进行_TileCount大小的缩放
    float2 uv = i.uv*_TileCount;
    //进行向下取整
    float2 posIndex = floor(uv);
    //如果posIndex.x + posIndex.y为偶数则同奇同偶
    float value = (posIndex.x + posIndex.y)%2;
    //value只可能取0或1
    return lerp(_Color1,_Color2,value);      
}  
```

# 五、动态效果

## 帧序列动画

- 如下图所示，一张图中有许多小图，因此只需要每帧从左到右从上到下取其中的图就可以实现动态效果

```c#
fixed4 frag (v2f i) : SV_Target
{
    //得到当前帧 利用时间变量计算
    //_Time.y为开始到目前所经过的时间,一秒_Rows*_Colums帧
    float frameIndex = floor(_Time.y * _Speed) % (_Rows*_Colums);
    //计算当前帧所对应的纹理中的坐标值,以从左到右从上到下的顺序从每个小方格的左下角开始取样
    float2 frameUV = float2((frameIndex % _Colums)/_Colums,1-floor((frameIndex/_Colums)+1)/_Rows);
    //得到缩放比例
    float2 size = float2(1/_Colums,1/_Rows);
    //计算最终的uv采样坐标，最终的uv采样坐标起始点为frameUV，变化值为缩放后的i.uv
    float2 uv = i.uv*size + frameUV;
    float4 col = tex2D(_MainTex,uv);
    return col;
}
```



<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251029170905894.png" alt="image-20251029170905894" style="zoom:50%;" />

## 制作滚动背景

- 核心代码：float2 ScollUV = frac(i.uv + float2(_Time.y * _ScrollSpeedU,_Time.y * _ScrollSpeedV));
  其中frac(a) = a-floor(a);，利用这一特性就可以实现ScollUV的循环取值，达到滚动背景的效果

## 流动的2d河流效果

- 让一个长方形展现出如下图所示的波浪状，只需在模型空间下，偏移长方形的上下方向所在轴坐标就可以了

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251029200928591.png"  />

- 知识补充：

  > 渲染标签："DisableBatching" = "True"
  > //主要作用：
  > //是否对SubShader关闭批处理
  > //我们在制作顶点动画时，有时需要关闭该Shader的批处理
  > //因为我们在制作顶点动画时，有时需要使用模型空间下的数据
  > //而批处理会合并所有相关的模型，这些模型各自的模型空间会丢失，导致我们无法正确使用模型空间下相关数据
  >
  > //在实现流程的2D河流效果时，我们就需要让顶点在模型空间下进行偏移
  > //因此我们需要使用该标签，为该Shader关闭批处理

==难点==：
一定要注意坐标轴的方向，v.vertex为模型空间下的顶点坐标，想要对长方形进行上下的坐标位置偏移就要看上下方向是哪个坐标轴

```c#
Shader "Unlit/Lesson94_2DWater"
{
    Properties
    {
        _MainTex ("Texture", 2D) = "white" {}
        _Color("Color" , Color) = (1,1,1,1)
        //波动的幅度
        _WaveAmplitude("WaveAmplitude" , Float) = 1
        //频率
        _WaveFrequency("WaveFrequency" , Float) = 1
        //波长的倒数
        _InvWaveLength("InvWaveLength", Float) = 1
        _Speed("Speed" , float) = 1
    }
    SubShader
    {
        //水是透明的,"DisableBatching" = "True"用来关闭批处理
        Tags { "RenderType"="Transparent" "Queue"="Transparent" "IgnoreProjector"="True" "DisableBatching"="True" }

        Pass
        {
            CGPROGRAM
            #pragma vertex vert
            #pragma fragment frag

            #include "UnityCG.cginc"

            struct v2f
            {
                float2 uv : TEXCOORD0;
                float4 vertex : SV_POSITION;
            };

            sampler2D _MainTex;
            float4 _MainTex_ST;
            float4 _Color;
            float _WaveAmplitude;
            float _WaveFrequency;
            float _InvWaveLength;
            float _Speed;

            v2f vert (appdata_base v)
            {
                v2f o;
                //模型空间下的偏移位置
                float4 offset;
                //在模型空间中模型的上下是x轴，因此让它在模型空间的x轴方向进行偏移
                //左右是z轴，因此可以以z轴坐标为区别，使z值不同坐标在x轴上表现出不同的偏移效果
                //_WaveAmplitude = sin(_Time.y);
                offset.x = sin(_Time.y * _WaveFrequency + v.vertex.z* _InvWaveLength)* _WaveAmplitude;
                offset.yzw = float3(0,0,0);
                o.vertex = UnityObjectToClipPos(v.vertex + offset);
                o.uv = v.texcoord * _MainTex_ST.xy + _MainTex_ST.zw;
                o.uv+=float2(0,_Time.y * _Speed);
                return o;
            }

            fixed4 frag (v2f i) : SV_Target
            {
                float4 col= tex2D(_MainTex,i.uv);
                col.rgb = col.rgb *_Color.rgb;
                return col;
            }
            ENDCG
        }
    }
}
```

==注意：使用mul(unity_WorldToObject,float4(_WorldSpaceCameraPos,1));将世界空间坐标转化为模型空间时，被转化的坐标一定要是float4==

## 广告牌效果

广告牌效果有全向广告牌和轴对齐广告牌
![image-20251030155653690](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251030155653690.png)![image-20251030155713313](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251030155713313.png)

- 核心原理是：旋转模型空间坐标系让其始终面向摄像机，计算方式如下：

![image-20251030155820256](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251030155820256.png)

![image-20251030155845936](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251030155845936.png)

然后将新顶点传回到裁剪空间中就可以了,实现核心代码如下。

```c#
v2f vert (appdata_base v)
{
    v2f o;
    //新坐标系中心点，依旧使用原模型空间的中心点
    float3 center = float3(0,0,0);
    //计算z轴
    //float3 camerInObjectPos = UnityWorldToObjectDir(_WorldSpaceCameraPos);
    float3 camerInObjectPos = mul(unity_WorldToObject,float4(_WorldSpaceCameraPos,1));
    //得到z轴对应的向量
    float3 normalDir = camerInObjectPos - center;
    //与y轴相乘来控制z轴向量在y轴上的变化量
    normalDir.y *=_VerticalBillboarding;
    //单位化z轴
    normalDir = normalize(normalDir);
    //老y轴与z轴叉乘得出新x轴
    float3 upDir = normalDir > 0.999 ? float3(0,0,1) : float3(0,1,0);
    float3 rightDir = normalize(cross(normalDir,upDir));
    //z轴与新x轴叉乘得出新y轴
    upDir = normalize(cross(normalDir,rightDir));

    //得到顶点相对于新坐标系中心点的偏移位置
    float3 centerOffset = v.vertex.xyz - center;
    //计算更新后的顶点位置
    float3 newVertexPos = center + rightDir*centerOffset.x + upDir*centerOffset.y + normalDir * centerOffset.z;
    //将新顶点转换到裁剪空间中
    o.vertex = UnityObjectToClipPos(float4(newVertexPos,1));

    o.uv = v.texcoord*_MainTex_ST.xy + _MainTex_ST.zw;
    return o;
}

fixed4 frag (v2f i) : SV_Target
{
    fixed4 color = tex2D(_MainTex,i.uv);
    color *=_Color;
    return color;
}
```

### 补充：为何顶点动画要关闭批处理

- **`"DisableBatching"="True"`**：禁用批处理（动态合批或静态合批）。批处理会将多个物体合并为一个批次渲染以提升性能，但会破坏物体的局部坐标（因为合并后使用共享坐标系）。如果你的物体有基于模型空间的顶点动画（如波浪、飘动效果），批处理会导致动画异常，因此需要禁用。

但是关闭批处理会带来性能问题，可以去掉渲染标签"DisableBatching"="True"，通过：1.顶点颜色，2.uv通道，等方案去避免顶点动画渲染问题

### 补充：半透明物体如何投射阴影

- 问题：Unity中不会直接为透明度混合Shader处理阴影，可以在FallBack中设置一个非透明Shader，比如VertexLit、Diffuse等来强制投影。但是该Shader投射出来的阴影是没有经过顶点动画变化的模型阴影。如何才能投射出正确的阴影呢？

答：在阴影计算中会使用到v.vertex来进行阴影投射，因此我们需要添加一个自定义LightMode(灯光模式) 为 ShadowCaster(阴影投射) 的 Pass(渲染通道)，直接对v.vertex进行偏移计算，然后就会产生正确的阴影投射

```c#
v2f vert(appdata_base v)
{
    v2f o;
    //模型空间下的偏移位置
    float4 offset;
    //在模型空间中模型的上下是x轴，因此让它在模型空间的x轴方向进行偏移
    //左右是z轴，因此可以以z轴坐标为区别，使z值不同坐标在x轴上表现出不同的偏移效果
    //_WaveAmplitude = sin(_Time.y);
    offset.x = sin(_Time.y * _WaveFrequency + v.vertex.z* _InvWaveLength)* _WaveAmplitude;
    offset.yzw = float3(0,0,0);

    v.vertex = v.vertex + offset;
    //o.vertex = UnityObjectToClipPos(v.vertex + offset);
    //以下宏会自动使用v中的数据进行计算
    //转移阴影投射器法线偏移宏
    //用于在顶点着色器中计算和传递阴影投射所需的变量
    //主要做了
    //2-2-1.将对象空间的顶点位置转换为裁剪空间的位置
    //2-2-2.考虑法线偏移，以减轻阴影失真问题，尤其是在处理自阴影时
    //2-2-3.传递顶点的投影空间位置，用于后续的阴影计算
    TRANSFER_SHADOW_CASTER_NORMALOFFSET(o);
    return o;
}
```

# 六、屏幕后处理效果

## c#代码修改材质参数

```c#
public Color color;
[Range(0,20)]
public float SpecularNum;
// Start is called before the first frame update
void Start()
{
    //获取对象的渲染器
    Renderer renderer = GetComponent<Renderer>();
    if (renderer != null)
    {
        //shareMaterial与material的区别是material会创建一个专属于该物体的材质副本，修改material只会更改自身，不会修改使用相同材质球的物体
        //而shareMaterial是共享材质球，修改它，所有使用该材质球的对象都会受到影响
        Material material = renderer.sharedMaterial; //基本等价Material material = renderer.shareMaterial;，但有区别
        //或者获取身上的多个材质球
        //Material[] materials= renderer.materials;

        //material.color = color;//该语句只会修改 Shader 中名为 _Color 的颜色属性
        //以上语句等价为
        if (material.HasColor("_MainColor"))
        {
            material.SetColor("_MainColor", color);
            print(material.GetColor("_MainColor"));
        }
        if (material.HasFloat("_SpecularNum"))
            //修改材质中的属性
            material.SetFloat("_SpecularNum", SpecularNum);

        //修改渲染队列
        material.renderQueue = 2000;

        //修改材质球所用的shader
        //material.shader = Shader.Find("Unlit/TexandBlinn");

        //修改材质中纹理的缩放和偏移
        material.SetTextureOffset("_MainTex", new Vector2(0.5f, 0.5f));
        material.SetTextureScale("_MainTex", new Vector2(0.5f, 0.5f));
    }   
}
```

## 屏幕后处理基本实现原理

==重要基础知识==：在屏幕后处理中，渲染的对象是一个**覆盖整个屏幕的矩形（Quad）**，通常由 **2 个三角形组成**，所以只需要 **4 个顶点**（有时甚至只用 3 个）。因此顶点着色器只会执行四次（或三次）

- 什么是屏幕后处理：屏幕后期处理效果就是当游戏画面渲染完毕后，通过获取到该画面信息进行额外的效果处理

1、OnRenderImage函数来获取 游戏画面渲染完毕后的画面信息

> void OnRenderImage(RenderTexture source, RenderTexture destination) 
> 第一个参数：源渲染纹理，当前渲染得到的屏幕图像存储在该参数当中
> 第二个参数：目标渲染纹理，将经过处理后的图像写入到目标纹理中用于最终的显示

2、Graphics.Blit函数用于将一个图像从一个纹理复制到另一个纹理

> 1.将源纹理直接复制到目标纹理
> Graphics.Blit (Texture source, RenderTexture dest)
>
> 2.将源纹理复制到目标纹理并应用一个材质
> Graphics.Blit (Texture source, RenderTexture dest, Material mat, int pass= -1);
> source源纹理会被传递给mat材质中的Shader中名为_MainTex的纹理属性用于进行处理
> pass参数默认值为-1，表示会依次调用Shader内的所有Pass进行处理，否则，只会调用给定索引的Pass

```c#
//加入该特性 就不会对透明物体产生影响
//[ImageEffectOpaque]
private void OnRenderImage(RenderTexture source, RenderTexture destination)
{
    ////1.将源纹理直接复制到目标纹理
    //Graphics.Blit(source, destination);
    //把源纹理 通过 材质球当中的Shader进行效果处理 然后写入到目标纹理中 最终呈现在屏幕上
    Graphics.Blit(source, destination, material);
}
```

==注意==：以上c#脚本只能挂载在Camera上，因为OnRenderImage的执行依赖相机的渲染流程。会出现material中的shader对source处理后的效果

## 亮度、饱和度、对比度

### 亮度

想要改变图像颜色的亮度
只需要对图像的每个像素进行加法(减法 - 加负数)或乘法(除法 - 乘小数)运算即可实现
增加亮度就是 增加像素的RGB值
减小亮度则是 减少像素的RGB值

也就是说我们只需要在Shader当中加入一个控制亮度的float类型的变量
然后用颜色的RGB乘以该变量或者加上该变量即可，一般我们会采用乘法的形式
即：
最终颜色 = 原始颜色 * 亮度变量
亮度变量 > 1 时，图像变亮
亮度变量 < 1 时，图像变暗
亮度变量 = 1 时，图像不变

### 饱和度

1、计算灰度值

> 常用的权重基于Rec. 709标准（高清电视和许多数字图像格式中常用的标准）
>   R 红色通道的权重：0.2126
>   G 绿色通道的权重：0.7152
>   B 蓝色通道的权重：0.0722
>   这些权重反映了人眼对绿色最敏感，对蓝色最不敏感
>   加权平均法公式：
>   灰度值（亮度）L = 0.2126 * R + 0.7152 * G + 0.0722 * B

2.生成灰度颜色

>   利用第一步中计算出来的灰度值，生成一个灰度颜色
>   灰度颜色 = (L, L, L)

3.插值计算

>  使用插值函数lerp，在灰度颜色和原始颜色之间进行插值运算
>   插值系数就是用于控制饱和度的float类型的变量
>   公式如下：
>   最终颜色 = lerp(灰度颜色, 原始颜色, 饱和度变量)
>   lerp计算原理：最终颜色 = 灰度颜色 + (原始颜色 − 灰度颜色)*饱和度变量
>   饱和度变量 = 0时，结果为灰度颜色
>   饱和度变量 = 1时，保持原始颜色不变
>   饱和度变量 = 0~1之间时，灰度颜色和原始颜色的混合
>   饱和度变量 > 1时，颜色的RGB值超出原始范围，从而使颜色看起来更饱和

### 对比度

想要改变图像颜色的对比度，只需要对图像的每个像素的颜色值 相对于中性灰色进行插值来实现
基本原理为以下两步：
1.声明中性灰色变量，即RGB都为0.5的颜色变量
  中性灰颜色 = (0.5, 0.5, 0.5)
2.在中性灰色和原始颜色之间进行插值运算
  最终颜色 = lerp(中性灰色, 原始颜色, 对比度变量)
  对比度变量 = 0时，此时对比度降到最低，变为中性灰色
  对比度变量 = 1时，保持原始颜色不变
  对比度变量 = 0~1之间时，降低对比度效果，图像的亮度差异减少，使图像颜色看起来更平淡
  对比度变量 > 1时，颜色的RGB值超出原始范围，从而使颜色亮部更亮，暗部更暗，从而增加对比度

### 计算方式

创建一个用于屏幕后处理的shader，主代码如下，其中_MainTex就是屏幕最后的渲染画面信息，然后对该信息进行再处理

然后使用c#脚本将其作用到最终显示上

```C#
fixed4 frag (v2f i) : SV_Target
{
    //从捕获的主纹理中采样
    fixed4 renderTexColor = tex2D(_MainTex,i.uv);

    //亮度
    fixed3 finalColor = renderTexColor * _Brightness;
    //饱和度
    float L = finalColor.r * 0.2126 + finalColor.g * 0.7152 + 0.0722 * finalColor.b;
    finalColor = lerp(fixed3(L,L,L),finalColor,_Saturation);
    //对比度
    finalColor = lerp(fixed3(0.5,0.5,0.5),finalColor,_Contrast);

    return fixed4(finalColor,1);
}
```

```C#
protected virtual void OnRenderImage(RenderTexture source, RenderTexture destination)
{
    UpdateProperty();

    if (material != null)
        Graphics.Blit(source, destination, material);//该材质中的shader就是上边的shader
    else
        Graphics.Blit(source, destination);
}

/// <summary>
/// 更新相关属性
/// </summary>
protected virtual void UpdateProperty()
{
    if (material != null)
    {
        material.SetFloat("_Brightness", Brightness);
        material.SetFloat("_Saturation", Saturation);
        material.SetFloat("_Contrast", Contrast);
    }
}
protected Material material
{
    get
    {
        if (shader == null || !shader.isSupported)
            return null;
        else
        {
            //避免每次都new材质球
            if (_material != null && _material.shader == shader)
                return _material;

            //用目标shader创建一个动态材质球
            _material = new Material(shader);
            //不希望材质球被保存下来 因此加一个标识
            _material.hideFlags = HideFlags.DontSave;
            return _material;
        }
    }
}
```

## 边缘检测

- 如何进行卷积计算？
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251031145502006.png" alt="image-20251031145502006" style="zoom: 80%;" />

- 如何得到最终颜色？
  ![image-20251031145559050](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251031145559050.png)

- 那么问题来了，又该如何得到当前像素点的周围的八个像素位置呢?

  已知uv坐标为某个像素的坐标位置，那么将该位置上下左右移动一个像素就可以得到想要的周围的像素位置了因此可以使用以下变量
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251031150309521.png" alt="image-20251031150309521" style="zoom:80%;" />

  然后通过下图的计算就可以了
  ![image-20251031150635607](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251031150635607.png)

  以下是计算灰度值和梯度值的函数

```c#
//计算颜色的灰度值
fixed calcLuminance(fixed4 color)
{
    return 0.2126*color.r + 0.7152*color.g + 0.0722*color.b;
}

//Sobel算子相关的卷积计算
half Sobel(v2f o)
{
    //Sobel算子对应的两个卷积核
    half Gx[9] = {-1, -2, -1,
                   0,  0,  0,
                   1,  2,  1};
    half Gy[9] = {-1, 0, 1,
                  -2, 0, 2,
                  -1, 0, 1};
    half L;//灰度值
    half edgeX = 0;//水平方向梯度值
    half edgeY = 0;//数值方向梯度值
    for (int i = 0; i < 9; i++)
    {
        //采样颜色后 计算灰度值 并记录下来
        L = calcLuminance(tex2D(_MainTex, o.uv[i]));
        edgeX += L * Gx[i];
        edgeY += L * Gy[i];
    }
    //最终的一个该像素的梯度值
    //half G = abs(edgeX) + abs(edgeY);
    return abs(edgeX) + abs(edgeY);
}
fixed4 frag (v2f i) : SV_Target
{
    //利用索贝尔算子计算梯度值
    half edge = Sobel(i);
    //利用计算出来的梯度值在原始颜色 和边缘线颜色之间进行插值
    fixed4 withEdgeColor = lerp(tex2D(_MainTex, i.uv[4]), _EdgeColor, edge);
    //纯色上描边
    fixed4 onlyEdgeColor = lerp(_BackgroundColor, _EdgeColor, edge);
    //通过程度变量 去控制 是纯色描边 还是 原始颜色描边 在两者之间 进行过渡
    return lerp(withEdgeColor, onlyEdgeColor, _BackgroundExtent);
}
```

## 高斯模糊效果

- 什么是高斯模糊？基本原理是？

  > 高斯模糊：平滑图像并减少图像噪声和细节的图像处理技术,高斯模糊的主要目的是使图像的边缘和细节变得模糊和平滑 
  >
  > 高斯模糊相当于利用Shader 代码自动给屏幕图像进行模糊处理
  >
  > 基本原理：高斯模糊是利用高斯函数计算出高斯滤波核中每个元素并进行归一化处理后， 再和目标像素通过卷积计算后得到最终的效果

- 高斯滤波核

  > 高斯滤波核也称为高斯核，它其实就是一个N x N 的卷积核 它的大小可以自定义，但是一般会是一个奇数x 奇数的大小 通常会是一个3x3 、5x5、7x7、9x9 的大小
  >
  > 滤波核越大，模糊效果越明显，从效果和效率综合考虑，我们通常会使用5x5 的大小
  >
  > 高斯滤波核中各元素的具体值，我们通过高斯函数来确定

### 高斯滤波核中各元素的计算

1、使用高斯函数计算

将各元素的x，y带入高斯函数计算得到
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251031212827663.png" alt="image-20251031212827663" style="zoom: 50%;" />

2、归一化处理
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251031213004752.png" alt="image-20251031213004752" style="zoom:50%;" />

注意：高斯滤波核中的数值是定死的规则，可以直接写死参与计算

### 高斯模糊效果的计算公式优化

1、计算公式的优化

利用二维高斯函数的数学特性—— 可分离性，对高斯函数进行分离
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251031213230715.png" alt="image-20251031213230715" style="zoom:50%;" />

Gx 和 Gy 可以分别代表沿x轴和y轴的一维高斯函数

我们只需要让每个像素分别与Gx 进行水平卷积计算，与Gy进性垂直卷积计算，再将最终的计算结果相乘即可得出和之前一样的结果
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251031213400484.png" alt="image-20251031213400484" style="zoom:50%;" />

- 优化结果
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251031213518890.png" alt="image-20251031213518890" style="zoom:50%;" />

2、模糊程度的优化

> 在Shader中我们不会提供控制高斯滤波核大小的参数，我们的滤波核始终会使用5x5大小的
>
> 这样为了得到更加模糊的效果，一般会使用以下三种方式

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251031213747827.png" alt="image-20251031213747827" style="zoom:50%;" />

## 高斯模糊效果的基础实现

### 知识补充

- 预处理指令CGINCLUDE...中间包裹共享CG代码...ENDCG：

  > 我们将在Shader中利用两个Pass来分别计算水平卷积和竖直卷积，而两个pass会存在相同的代码，因此可以使用以上指令。

- RenderTexture.GetTemporary方法

  > 它的作用是获取一个临时的RenderTexture对象，我们可以利用它来存储中间结果

### 基础实现

- shader中

  在共享代码段中写出水平和竖直方向上的顶点着色器函数，用于确定水平和竖直行列的像素uv坐标

  然后在片元着色器中：根据卷积核与像素点信息相乘，再累加得到最终颜色信息
  ```c#
  //水平方向的顶点色器函数
  v2f verBlurHorizontal(appdata_base v)
  {
      v2f o;
      o.vertex = UnityObjectToClipPos(v.vertex);
      //4 2 0 1 3的序列顺序为在5*5图像的一行
      o.uv[0] = v.texcoord;
      o.uv[1] = v.texcoord + _MainTex_TexelSize.xy * half2(1,0)*_BlurSpread;
      o.uv[2] = v.texcoord + _MainTex_TexelSize.xy * half2(-1,0)*_BlurSpread;
      o.uv[3] = v.texcoord + _MainTex_TexelSize.xy * half2(2,0)*_BlurSpread;
      o.uv[4] = v.texcoord + _MainTex_TexelSize.xy * half2(-2,0)*_BlurSpread;
      return o;
  }
  
  //竖直方向的顶点色器函数
  v2f verBlurVertical(appdata_base v)
  {
      v2f o;
      o.vertex = UnityObjectToClipPos(v.vertex);
      //4 2 0 1 3的序列顺序为在5*5图像的一行
      o.uv[0] = v.texcoord;
      o.uv[1] = v.texcoord + _MainTex_TexelSize.xy * half2(0,1)*_BlurSpread;
      o.uv[2] = v.texcoord + _MainTex_TexelSize.xy * half2(0,-1)*_BlurSpread;
      o.uv[3] = v.texcoord + _MainTex_TexelSize.xy * half2(0,2)*_BlurSpread;
      o.uv[4] = v.texcoord + _MainTex_TexelSize.xy * half2(0,-2)*_BlurSpread;
      return o;
  }
  
  //片元着色器函数
  //两个pass可以使用同一个，把里面的逻辑写的通用即可
  fixed4 fragBlur(v2f i):SV_TARGET
  {
      //卷积核，只需要三个数
      float weight[3] = {0.4026, 0.2442, 0.0545};
      //先计算当前像素点
      fixed3 sum = tex2D(_MainTex, i.uv[0]).rgb* weight[0];
  
      //去计算左右偏移1个单位的 和 左右两个单位的 对位相乘 再累加
      for(int j=1;j<3;j++)
      {
          sum +=tex2D(_MainTex, i.uv[j*2-1]).rgb * weight[j] + tex2D(_MainTex, i.uv[j*2]).rgb * weight[j];
      }
  
      return fixed4(sum,1);
  }
  ```

- c#中
  用 RenderTexture buffer = RenderTexture.GetTemporary(rtW, rtH, 0);作为中间变量，通过Graphics.Blit(source, buffer , material, 0);       Graphics.Blit(buffer, destination, material, 1);来完成水平和竖直方向的卷积计算并传回摄像机。

## Bloom

Bloom效果就是高亮的朦胧感，如下图所示，左侧是原图，右侧是添加Bloom效果后的图片
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251103173912440.png" alt="image-20251103173912440" style="zoom: 50%;" /><img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251103173827037.png" alt="image-20251103173827037" style="zoom:50%;" />

### 基本原理

- 主要有三个步骤

  > 1.提取:提取原图像中的亮度区域存储到一张新纹理中
  > 2.模糊:将提取出来的纹理进行模糊处理(一般采用高斯模糊)
  > 3.合成:将模糊处理后的亮度纹理和源纹理进行颜色叠加

### 提取

基于亮度阈值_LuminanceThreshold调节颜色的亮度，若val为0则为黑色，越接近1越接近原始颜色

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251103162234399.png" alt="image-20251103162234399" style="zoom: 80%;" />

### 模糊处理

![image-20251103193841163](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251103193841163.png)

使用UsePass来复用高斯模糊中的两个pass，处理后会在c#脚本中将处理前两步处理后的纹理存储到_Bloom纹理属性中，以方便下一步进行合成

### 合成

合成时，在顶点着色器中需要判断纹理是否进行了y轴翻转

```c#
v2fBloom vert(appdata_base v)
{
    v2fBloom o;
    o.pos = UnityObjectToClipPos(v.vertex);
    //亮度纹理和主纹理要采样相同的地方进行颜色叠加
    o.uv.xy = v.texcoord;
    o.uv.zw = v.texcoord;

    //判断亮度纹理是否被unity自动进行y轴翻转
    #if UNITY_UV_STARTS_AT_TOP
    //如果纹素的y小于0 为=负数 表示需要对Y轴进行调整
    if(_MainTex_TexelSize.y<0)
        o.uv.w = 1-o.uv.w;
    #endif
    return o;
}

fixed4 frag(v2fBloom i):SV_TARGET
{
   return tex2D(_MainTex,i.uv.xy) + tex2D(_Bloom,i.uv.zw);
}
```

## 运动模糊效果

运动模糊效果：

> 用于模拟真实世界中快速移动物体产生的模糊现象的图像处理技术,当一个物体以较高速度移动时，由于人眼或摄像机的曝光时间过长，该物体会在图像中留下模糊 的运动轨迹。

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251103203155768.png" alt="image-20251103203155768" style="zoom: 50%;" />

- 我们使用哪种方式呢？

  > 基于累积缓存的改编版， 我们只需要用一个RenderTexture记录上一次渲染的信息，然后不断地将上一帧渲染图像叠加到当前的图像中去，从而产生一种运动轨迹的视觉效果

- 该方式的主要思路
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251103203733856.png" alt="image-20251103203733856" style="zoom:50%;" />
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251103203857584.png" alt="image-20251103203857584" style="zoom: 80%;" />

 ```c#
 //第一个pass用于混合RGB通道
 Pass
 {
     //(源颜色 * _BlurAmount) + (目标颜色 * (1 - _BlurAmount))
     Blend SrcAlpha OneMinusSrcAlpha //SrcAlpha为原颜色的透明度值
     //只改变颜色缓冲区中的RGB通道
     ColorMask RGB
 
     CGPROGRAM
     #pragma vertex vert
     #pragma fragment fragRGB
 
     fixed4 fragRGB (v2f i) : SV_Target
     {
        //此时采样的颜色的透明度值是自定义的_BlurAmount，因此混合程度也会是可控的
         return fixed4(tex2D(_MainTex,i.uv).rgb, _BlurAmount);
     }
     ENDCG
 }
 pass
 {
     Blend One  Zero
     //只改变颜色缓冲区中的A通道
     ColorMask A
 
     CGPROGRAM
     #pragma vertex vert
     #pragma fragment fragA
 
     fixed4 fragA (v2f i) : SV_Target
     {
         //因为只会混合A通道中的，并且混合程度是固定的，因此可以全部采样
         return fixed4(tex2D(_MainTex,i.uv));
     }
     ENDCG
 }
 ```

# 七、深度和法线纹理

## 深度和法线纹理基础

- 深度纹理是unity帮我们获得的，得到深度纹理的基础条件是：

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251104163507614.png" alt="image-20251104163507614" style="zoom:50%;" />

- 得到深度纹理和法线纹理需要使用的代码
  ![image-20251104163739284](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251104163739284.png)

### 脚本解释

- SAMPLE_DEPTH_TEXTURE 宏与tex2D的区别： 

  > 它是用于从深度纹理中进行采样的宏，相比直接用tex2D进行采样，它在内部会帮助我们适配各 种不同的平台，因为不同平台对深度纹理的采样规则会有所不同，因此我们使用它。 它采样得到的深度值是裁剪空间下的z分量转换到0~1之间的结果
  
  ==注意：==SAMPLE_DEPTH_TEXTURE宏的得到的是**摄像机裁剪空间（clip space）Z 分量**在经过0-1投影后的结果，所以取值范围为0-1

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251104164244582.png" alt="image-20251104164244582" style="zoom: 50%;" />

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251104164311952.png" alt="image-20251104164311952" style="zoom:50%;" />

无论怎样，最终得到的都是观察空间下的法线和线性深度值

## 深度纹理实现运动模糊效果

### 原理

==注意==：该方式只适合场景静止、摄像机快速移动的情况。

![image-20251107180600815](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251107180600815.png)

取出深度值后与uv坐标组成float4组合坐标，然后转换其取值范围
![image-20251107180620349](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251107180620349.png)

### 具体实现

- ==注意== ：在CG语言中矩阵通常为float几x几等等，在c#中矩阵为Matrix几x几。

- 关于**mul()**函数：该函数大多数情况等同于“*****”，只有当两参数都为行或列向量时，“*****”会执行对位相乘而得到一个新的向量，而mul()不可以执行这样的计算。

- 具体实现代码

shader代码知识点：

1、透视除法，当 `w ≠ 1` 时，齐次坐标并不直接对应三维空间中的点，需要通过 **`(x/w, y/w, z/w)`** 转换为三维坐标，这个过程就是 “透视除法”。

2、什么时候会使用透视除法？  任何涉及**投影矩阵变换**的坐标计算后，都需要执行透视除法来保证w=1；

```c#
v2f vert (appdata_base v)
{
    v2f o;
    o.vertex = UnityObjectToClipPos(v.vertex);
    o.uv = v.texcoord;
    o.uv_depth = v.texcoord;
    //多平台是建议进行判断,翻转判断
    #if UNITY_UV_STARTS_AT_TOP
        if(_MainTex_TexelSize.y < 0)
            o.uv_depth.y = 1-o.uv_depth.y;
    #endif
    return o;
}

fixed4 frag (v2f i) : SV_Target
{
    //得到裁剪空间下的两个点
    //获取深度值
    float depth = SAMPLE_DEPTH_TEXTURE(_CameraDepthTexture,i.uv);
    //裁剪空间下的组合坐标
    float4 nowClipPos = float4(i.uv.x * 2 - 1, i.uv.y * 2 - 1, depth * 2 - 1, 1);
    //转化为世界空间下的坐标
    float4  nowWorldPos = mul(_ClipToWorldMatrix,nowClipPos);
    //齐次除法，保证w值为1
    nowWorldPos/=nowWorldPos.w;
    //利用上一帧的变换矩阵 得到上一帧对应的裁剪空间下的点
    float4 oldClipPos = mul(_FrontWorldToClipMatrix,nowWorldPos);
    //齐次除法，保证w值为1
    oldClipPos/=oldClipPos.w;

    //得到运动方向,裁剪空间下的xy平面一定与屏幕平行，因此只需要两坐标的xy相减
    float2 moveDir = (nowClipPos.xy - oldClipPos.xy)/2;

    //进行模糊处理
    float2 uv = i.uv;
    fixed4 Color = fixed4(0,0,0,0);
    for(int j=0;j<3;j++)
    {
        Color += tex2D(_MainTex,uv);
        uv +=moveDir*_BlurSize;
    }
    //计算叠加三次后的平均值 相当于就是在进行模糊处理了
    Color /=3;
    return fixed4(Color.rgb,1);
}
```

c#代码知识点:

1、在OnRenderImage函数中很巧妙地使用frontWorldToClipMatrix与frontWorldToClipMatrix.inverse（取逆矩阵）分别在计算frontWorldToClipMatrix.inverse的前后讲该值传给对应的变换矩阵，来达到此帧和上一帧的效果

2、在 Camera.main中提供了现有的变换矩阵， Camera.main.projectionMatrix和Camera.main.worldToCameraMatrix。其余还有localToWorldMatrix、worldToLocalMatrix

```c#
[Range(0,1)]
public float blurSize = 0.5f;
//用于记录上一次的变换矩阵的变量
private Matrix4x4 frontWorldToClipMatrix;

private void Start()
{
    //开启深度纹理
    Camera.main.depthTextureMode = DepthTextureMode.Depth;
    //初始化上一次的变换矩阵 用 观察到裁剪变换矩阵（摄像机的透视矩阵） * 世界到观察变换矩阵
    //得到的 就是 世界空间到裁剪空间的变换矩阵
    //frontWorldToClipMatrix = Camera.main.projectionMatrix * Camera.main.worldToCameraMatrix;
}

private void OnEnable()
{   
    //初始化上一次的变换矩阵 用 观察到裁剪变换矩阵（摄像机的透视矩阵） * 世界到观察变换矩阵
    //得到的 就是 世界空间到裁剪空间的变换矩阵
    //有时我们会在界面上让脚本失活，每次激活时 可以初始化一次
    frontWorldToClipMatrix = Camera.main.projectionMatrix * Camera.main.worldToCameraMatrix;
}

protected override void OnRenderImage(RenderTexture source, RenderTexture destination)
{
    if (material != null)
    {
        //设置模糊程度
        material.SetFloat("_BlurSize", blurSize);
        //设置上一帧世界空间到裁剪空间的矩阵
        material.SetMatrix("_FrontWorldToClipMatrix", frontWorldToClipMatrix);
        //计算这一帧的变换矩阵
        frontWorldToClipMatrix = Camera.main.projectionMatrix * Camera.main.worldToCameraMatrix;
        //设置这一帧的 裁剪到世界空间的变换矩阵
        material.SetMatrix("_ClipToWorldMatrix", frontWorldToClipMatrix.inverse);
        //进行屏幕后期处理
        Graphics.Blit(source, destination, material); 
    }
    else
        Graphics.Blit(source, destination);
}
```

## 全局雾效



### 使用深度值来自定义全局雾效

1、计算摄像机指向屏幕各顶点的方向向量

需要在c#中计算出摄像机指向屏幕各顶点的方向向量，并将这4个方向向量传入顶点着色器中，顶点着色器就会利用插值的方式来计算出摄像机到各个像素的方向向量。计算的方式如下图所示：其中FOV为视锥体角度、Near为近裁剪面距离、Far为远裁剪面距离、aspect为屏幕的宽高比。通过以上的数据来计算摄像机指向屏幕各顶点的向量。
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251110165911358.png" alt="image-20251110165911358" style="zoom:80%;" />

2、计算摄像机到四个顶点的距离

使用相似三角形的方式，来计算出刚刚四条射线上的点到摄像机的距离
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251110172051777.png" alt="image-20251110172051777" style="zoom:80%;" />

### 具体实现

- c#代码知识点

1、矩阵单独为行赋值：使用rayMatrix.SetRow(数字，行向量)可以为rayMatrix矩阵的某行进行赋值

2、Camera.main下的变量：使用Camera.main可以点出摄像机夹角、摄像机近裁剪面的距离、窗口的比例（fieldOfView、nearClipPlane、aspect）

按步骤计算出四个包含深度值变化的向量，并存到rayMatrix矩阵中

```c#
protected override void UpdateProperty()
{
    if (material != null)
    {
        //得到摄像机夹角
        float halfFov = Camera.main.fieldOfView/2f;
        //得到摄像机近裁剪面的距离
        float near = Camera.main.nearClipPlane;
        //得到窗口的比例
        float aspect = Camera.main.aspect;

        //计算高的一半  ,乘以Mathf.Deg2Rad来角度转弧度
        float halfH = near * Mathf.Tan(halfFov * Mathf.Deg2Rad);
        
        //计算宽的一半
        float halfW = halfH * aspect;

        //计算竖直向上的和水平向右的偏移向量
        Vector3 toTop = Camera.main.transform.up * halfH;
        Vector3 toRight = Camera.main.transform.right * halfW;
        //计算摄像机到屏幕四个顶点的向量
        Vector3 TL = Camera.main.transform.forward * near + toTop - toRight;
        Vector3 TR = Camera.main.transform.forward * near + toTop + toRight;
        Vector3 BL = Camera.main.transform.forward * near - toTop - toRight;
        Vector3 BR = Camera.main.transform.forward * near - toTop + toRight;
        //为了让深度值计算出来是两点间的距离，而不是z轴方向的长度 所以需要一个缩放值
        float scale = TL.magnitude / near;
        //真正想要的四条射线
        TL = TL.normalized * scale;
        TR = TR.normalized * scale;
        BL = BL.normalized * scale;
        BR = BR.normalized * scale;
        //将四个变量存到对应矩阵中
        rayMatrix.SetRow(0, BL);
        rayMatrix.SetRow(1, BR);
        rayMatrix.SetRow(2, TR);
        rayMatrix.SetRow(3, TL);

        //设置材质球相关的属性
        material.SetColor("_FogColor", fogColor);
        material.SetFloat("_FogDensity", fogDensity);
        material.SetFloat("_FogStart", fogStart);
        material.SetFloat("_FogEnd", fogEnd);
        material.SetMatrix("_RayMatrix", rayMatrix);
    }
```

- shader代码知识点

1、在屏幕后处理中，渲染的对象是一个**覆盖整个屏幕的矩形（Quad）**，通常由 **2 个三角形组成**，所以只需要 **4 个顶点**（有时甚至只用 3 个）。因此顶点着色器只会执行四次（或三次），通过uv坐标来判断这次是哪个顶点，然后赋值上对应的ray值

```c#
 v2f vert (appdata_base v)
 {
     v2f o;
     o.vertex = UnityObjectToClipPos(v.vertex);
     o.uv = v.texcoord;
     o.uv_depth = v.texcoord;
     //顶点着色器函数 每个顶点都会执行一次
     //对于屏幕后处理来说只有四个顶点，因此顶点着色器只会执行四次
     //通过uv坐标来判断应该使用_RayMatrix的哪个向量
     int index=0;
     if(v.texcoord.x<0.5)
     {
         if(v.texcoord.y>0.5)
             index = 3;
         else
             index = 0;
     }
     else
     {
         if(v.texcoord.y>0.5)
             index = 2;
         else
             index = 1;
     }

     #if UNITY_UV_STARTS_AT_TOP
     if(_MainTex_TexelSize.y<0)
     {
         o.uv_depth.y = 1 - o.uv_depth.y;
         index = 3-index;
     }
     #endif
     o.ray = _RayMatrix[index];
     return o;
 }

 fixed4 frag (v2f i) : SV_Target
 {
     //深度纹理采样 z分量距离
     float depth = LinearEyeDepth(SAMPLE_DEPTH_TEXTURE(_CameraDepthTexture,i.uv_depth));
     //计算世界空间下 像素的坐标
     float3 worldPos = _WorldSpaceCameraPos + i.ray * depth; 
     //雾相关的计算
     //混合因子
     float f = (_FogEnd - worldPos.y)/(_FogEnd - _FogStart);
     //取0~1之间 超过会取极值
     f = saturate(f * _FogDensity);

     fixed3 color = lerp(tex2D(_MainTex,i.uv).rgb,_FogColor.rgb,f);
     return fixed4(color.rgb,1);
 }
```

==问题保留：翻转判断。。。。。==

## 深度法线纹理边缘检测

### 基本原理

在2d图像中使用卷积计算的方式往往更能勾勒出图像边缘（此方法是依据图像颜色来画出来边缘的），

在3D场景中更适合此方法（因为有着不同的法线和深度信息）

#### 步骤

1、取对角线上的元素，并使用采样偏移距离变量_SampleDistance来控制边缘线的粗细程度。
因为采样距离越大，越多的像素点被归类在边缘像素点上，则边缘线越大
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251111153536317.png" alt="image-20251111153536317" style="zoom:80%;" />

2、然后计算对角线像素的深度值和法线值之差，判断
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251111154010073.png" alt="image-20251111154010073" style="zoom:50%;" />

### 具体实现

- shader脚本实现知识点

1、主要是CheckSame函数，将深度法线纹理中的half4数据提出来后，xy是法线信息，zw是深度信息。要想得到具体的值还需要再使用函数来提取出来。在比较时可以直接使用xy值进行计算。

```c#
bool CheckSame(float4 point1,float4 point2)
{
    //取出两点的法线和深度信息。
    //在depthNormal[i]里，xy存的是法线信息，zw存的是深度信息
    float point1Depth = DecodeFloatRG(point1.zw);
    float point2Depth = DecodeFloatRG(point2.zw);
    //直接使用法线信息，不用提取出来具体的法线值也可以进行法线间的比较
    half2 point1Normal = point1.xy;
    half2 point2Normal = point2.xy;

    //计算两法线的差值，并判断是否在同一平面上
    half2 diffNormal = abs(point1Normal-point2Normal) * _SensitivityNormal;
    bool isSameNormal = (diffNormal.x+diffNormal.y)<0.1;

    //计算两深度值的差值，并判断是否小于某阈值
    float diffDepth = abs(point1Depth-point2Depth) * _SensitivityDepth;
    bool isSameDepth = diffDepth< 0.1*point1Depth;
    //如果
    return isSameNormal*isSameDepth ? 1 : 0;
}

fixed4 frag (v2f i) : SV_Target
{
    ////获取四个点的深度和法线信息
    ////用于存储四个深度值和法线值
    //float depths[4];
    //float3 normals[4];

    half4 depthNormal[5];
    depthNormal[0] = (0,0,0,0);
    for(int j=1;j<5;j++)
    {
        //取出深度法线值，再分别赋值给对应的数组元素
        depthNormal[j] = tex2D(_CameraDepthNormalsTexture,i.uv[j]);
        //DecodeDepthNormal(depthNormal,depths[i],normals[i]);
    }

    bool diagonal1 = CheckSame(depthNormal[1],depthNormal[2]);
    bool diagonal2 = CheckSame(depthNormal[3],depthNormal[4]);
    //判断其中有一个为不是一个平面的，那么就被判定为边缘
    bool edgelerpValue = diagonal1*diagonal2 ? 1 : 0;

    //边缘颜色与原图的插值
    fixed4 withEdgeColor = lerp(_EdgeColor,tex2D(_MainTex,i.uv[0]), edgelerpValue);
    //边缘颜色与纯色背景的插值
    fixed4 OnlyEdgeColor = lerp(_EdgeColor,_BackgroundColor, edgelerpValue);

    //控制是否要原来的背景颜色
    return lerp(withEdgeColor,OnlyEdgeColor,_EdgeOnly);
}
```



