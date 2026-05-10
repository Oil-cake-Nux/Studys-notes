# 流光效果

什么是流光效果？

流光效果的原理就是让UV坐标沿着一个固定的方向持续递增。然后用偏移后的UV坐标对纹理贴图进行采样就行了
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251112165639748.png" alt="image-20251112165639748" style="zoom: 50%;" />

```C#
Tags {"Queue" = "Transparent" "RenderType"="Transparent"  }
ZWrite Off
Blend One One
```

# 描边效果

什么是描边效果及其原理？

使用两个pass，一个pass通过增加顶点向法线的方向偏移来实现一个膨胀的纯色渲染

要点是Tags{"Queue"= "Transparent" }，并且第一个pass要关闭深度写入

```c#
v2f vert (appdata_base v)
{
    v2f o;
    //让顶点朝向法线方向移动，移动的量就是描边的粗细
    float3 vertex1 = v.vertex.rgb + v.normal.rgb * _Distance*0.01;
    o.vertex = UnityObjectToClipPos(fixed4(vertex1,1));
    o.uv = TRANSFORM_TEX(v.texcoord, _MainTex);
    return o;
}
```

# 遮挡半透明效果

知识点补充：
![image-20251112203957157](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251112203957157.png)

1、遮挡半透明效果与以往普通透明的不同点：

以往都是实现透明物体，来为该物体编写透明shader，使得透明物体可以与后方的物体进行透明混合
而此方式是更改后方的物体，使得在后方物体被前方物体遮挡时能够与前方物体进行颜色混合，来实现一种透明效果

## 方法

如图所示是这次要实现的两种遮挡半透明效果：
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251112204424700.png" alt="image-20251112204424700" style="zoom: 50%;" />

### 半透明的实现

1、需要使用两个pass，第一个实现透明效果(也就是被遮挡的部分)，第二个pass是正常效果（正常效果只会出现未被遮挡的部分），就比较简单
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251112204611463.png" alt="image-20251112204611463" style="zoom:50%;" />

### X射线的实现

要点就是要使用 菲涅耳近似等式得到的结果来作为片元着色器传出颜色的透明度值，

> 因为假如物体是一个球,当在球的边缘时,视角方向和法线方向几乎垂直此时点乘的结果接近0，结果就会接近1，也就是几乎不透明，因此就会出现边缘不透明而中间透明的效果

![image-20251112205106080](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251112205106080.png)

```C#
fixed4 frag (v2f i) : SV_Target
{
    //将菲涅尔反射率公式算出来的值当作透明值,就可以实现x射线的效果
    //原因:假如物体是一个球,当在球的边缘时,视角方向和法线方向几乎垂直此时点乘的结果接近0，结果就会接近1，也就是几乎不透明
    float Fresnel = _FresnelScale+(1-_FresnelScale) * pow(1 - dot(normalize(i.wView),normalize(i.wNormal)),_FresnelN);
    return fixed4(_Color.rgb,Fresnel);
}
```

# 物体切割效果

## shader代码知识点

### VFACE语义：

Unity Shader中提供了一个语义 VFACE，它只能在片元着色器中使用，它可以作为参数传递给片元着色器

VFACE，1表示为正面，-1表示为背面，我们可以利用它判断该片元是模型正面还是背面片元，决定使用哪种纹理或颜色进行渲染，从而实现不同面不同纹理的效果。

### step()函数：

step(edge, x)，edge为阈值，当x大于阈值时返回1（或同维度的全 1 向量 / 矩阵），小于阈值时返回0（或同维度的全 0 向量 / 矩阵）。

### clip(x)：

剔除函数，如果参数x小于0，则会丢弃掉该片元，在片元着色器中使用。

```c#
fixed4 frag (v2f i,fixed face:VFACE) : SV_Target
{
    bool Value = 0;
    //clip(x),如果参数x小于0，则会丢弃掉该片元
    if(_CuttingDir==0)
        Value = step(_CutPos.x,i.wPos.x);
        //clip(i.wPos.x-_CutPos.x);
    else if(_CuttingDir==1)
        Value = step(_CutPos.y,i.wPos.y);
        //clip(i.wPos.y-_CutPos.y);
    else if(_CuttingDir==2)
        Value = step(_CutPos.z,i.wPos.z);
        //clip(i.wPos.z-_CutPos.z);
    if(_Invert)
        Value = 1-Value;
    if(Value==0)
        clip(-1);
    //VFACE1表示为正面，-1表示为背面，我们可以利用它判断该片元是
    //模型正面还是背面片元，决定使用哪种纹理或颜色进行渲染
    fixed4 col = face>0 ? tex2D(_MainTex,i.uv) : tex2D(_BackTex,i.uv);
    return col;
}
```

### [ExecuteAlways]

与头文件放在相同位置，作用是使该脚本在非play状态下也会自动执行

# 翻页效果

### sincos()

sincos(radians(_AngleProgress), s, c);，传入弧度，得到该弧度下的cos，sin值

### 实现方式

假如翻页旋转的轴在纸张的最左边。我想让纸张沿z轴方向翻转

> 1、平移：将所有的顶点向x轴正方向平移纸张一半的宽度单位；
>
> 2、旋转：顶点乘以对应的旋转矩阵；
>
> 3、平移回来：再沿x轴负方向平移纸张一半的宽度单位；
>
> 4、在翻转的过程中使顶点在x轴或y轴上进行偏移，来实现纸张褶皱的效果。

### 代码实现

知识点：

1、先平移再起伏，收缩x轴就会以转轴进行收缩，否则会以中心轴进行收缩

```c#
v2f vert (appdata_base v)
{
    v2f o;
    float s;
    float c;
    //传入弧度,得到该弧度下的cos，sin值
    sincos(radians(_AngleProgress), s, c);
    //波形权重,
    float WaveWeight = sin(radians(_AngleProgress));
    //在y轴上产生上下起伏
    
    //在x轴上进行向内收缩
    //if(v.vertex.x<0)
    //    v.vertex.x += v.vertex.x * WaveWeight * _WeightX;
    //if(v.vertex.x>=0)
        
    
    fixed4x4 turnMatrix = { c, -s, 0, 0,
                            s, c,  0, 0,
                            0, 0,  1, 0,
                            0, 0,  0, 1
                          };

    //平面为10x10单位，基于z轴旋转，因此按照x轴方向进行偏移
    v.vertex.x +=_MoveDis;
     
    //先平移再起伏，收缩x轴就会以转轴进行收缩，否则会以中心轴进行收缩
    v.vertex.y +=sin(v.vertex.x * _WaveLength) * WaveWeight * _WeightY;
    v.vertex.x -= v.vertex.x * WaveWeight * _WeightX;
    //平移后再旋转
    float4 pos= mul(turnMatrix,v.vertex);
    //平移回来
    pos.x -=_MoveDis;
    o.vertex = UnityObjectToClipPos(pos);
    o.uv = TRANSFORM_TEX(v.texcoord, _MainTex);   
    
    return o;
}
```

# 卡通风格效果

### 实现方式

1、复制Lesson54.shader的代码，此代码的作用是，由渐变纹理控制的漫反射，并且还有法线纹理。

2、然后使用如下阈值判断的方式来将光滑过度的高光变为棱角分明的高光

```C#
//半角方向
float3 halfDir = normalize(norlightDir+norviewDir);

//将pow( max(0, dot(法线单位向量, 半角单位向量)), 幂) 直接进行简化为以下
fixed spec = dot(normalize(tangentNormal),halfDir);
//与阈值进行对比，大于阈值则为1，此时就会显示出高光颜色。并且没有平滑的高光效果
spec = step(_SpecularValue,spec);
//Blinn_Phong
fixed3  Specularcolor =_SpecularColor.rgb * spec;
```

3、再创建一个pass来只渲染背面，来实现边缘线效果

# 素描风格效果

素描风格实现实际上就是修改兰伯特光照的光为从素描纹理中采样的颜色。

- 如下图所示，由六张素描纹理，依据兰伯特光照模型中的 max（0, 标准化后物体表面法线向量· 标准化后光源方向向量）*  （素描纹理数+ 1），来决定对哪些素描纹理进行采样并叠加颜色。
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251203155350750.png" alt="image-20251203155350750" style="zoom:50%;" />
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251203155535841.png" alt="image-20251203155535841" style="zoom: 50%;" />

# 噪声相关效果

- 噪声纹理：噪声纹理是存储噪声信息的纹理，它是一个灰度图，因此RGB值都相同，取任意一个就是噪声值
- clip(x)函数：在片元着色器中使用，当x小于0时，会丢弃该片元

## 消融效果

实现方式：

1、如何剔除像素？

> 使用如下图所示的脚本，当该片元的噪声值小于某阈值时，则丢弃。
> <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251204130836438.png" alt="image-20251204130836438" style="zoom: 50%;" />

2、如何处理边缘
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251204131620234.png" alt="image-20251204131620234" style="zoom: 50%;" />
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251204131745170.png" alt="image-20251204131745170" style="zoom:50%;" />
其中_Gradient为火焰消融的渐变纹理，当__Dissove为0时，即还未开始消融时，也会有一部分区域被判定为边缘而出现颜色异常，因此使用了以下的方法解决。
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251204132422017.png" alt="image-20251204132422017" style="zoom:50%;" />

## 水波效果

首先将噪声图转化为灰度图，然后使用老一辈们总结的模拟流动感的算法来实现

# ShaderGUI

创建C#脚本，使用该脚本继承ShaderGUI，然后就可以重写父类中的一些函数。在shader中最后面添加CustomEditor "Lesson127_ShaderGUI"，就可以使用该C#脚本来控制Inspector面板

## OnGUI函数

使用方式：public override void OnGUI(MaterialEditor materialEditor, MaterialProperty[] properties)

参数详解：materialEditor，MaterialEditor 类型，材质编辑器实例，提供绘制 GUI 控件的工具方法（如按钮、滑块、颜色选择器等）。

properties，MaterialProperty[]类型，存储的是Shader中的所有属性，用于获取 / 设置属性值。

- 获取Shader中的某属性的两种方式

> 1、使用FindProperty：MaterialProperty prop = FindProperty(" _ TestFloat", properties);，就可以获得Shader中名为_TestFloat的属性

```C#
public class Lesson127_CustomShaderInspector : ShaderGUI
{
    private bool isShow;

    public override void OnGUI(MaterialEditor materialEditor, MaterialProperty[] properties)
    {
        //base.OnGUI(materialEditor, properties);

        if (GUILayout.Button(isShow ? "隐藏所有属性设置" : "显示所有属性设置"))
            isShow = !isShow;

        //获取当前材质球
        Material material = materialEditor.target as Material;

        if (GUILayout.Button("重置材质球属性"))
        {
            material.SetTexture("_MainTex", null);
            material.SetFloat("_TestFloat", 0);
        }

        material.renderQueue = EditorGUILayout.IntField("渲染队列", material.renderQueue);

        if(isShow)
        {
            //MaterialProperty prop = FindProperty("_TestFloat", properties);
            ////自定义一个拖动条去设置TestFloat属性
            ////这种单独获取某一个属性的方式 就不需要使用中间变量 以及 对应的材质球设置了
            //prop.floatValue = EditorGUILayout.Slider("自定义float属性", prop.floatValue, -1, 1);

            //MaterialProperty prop2 = FindProperty("_MainTex", properties);
            //materialEditor.ShaderProperty(prop2, prop2.displayName);

            foreach (var item in properties)
            {
                if (item.displayName == "TestFloat")
                {
                    //自定义一个拖动条去设置TestFloat属性
                    item.floatValue = EditorGUILayout.Slider("自定义float属性", item.floatValue, -1, 1);
                    //material.SetFloat("_TestFloat", value);
                }
                else
                    //利用获取到的一个个的材质属性 利用Unity自带的Inspector窗口UI显示方式去显示这些属性
                    materialEditor.ShaderProperty(item, item.displayName);
            }
        }
    }
}
```

# Shader属性相关

## 什么是Shader变体？

> Shader变体就是基于一个Shader文件当中的代码，编译生成多个版本的Shader，它基于关键字来生成各种不同的版本。
>
> 举例说明
>         //一个Shader中有两个关键字
>         //每个关键字有两种状态（启用或禁用）
>         //最终生成的变体数量为2²=4
>         //变体 1：没有启用任何关键字（默认）。
>         //变体 2：启用了 关键字1。
>         //变体 3：启用了 关键字2。
>         //变体 4：同时启用了 关键字1 和 关键字2
>         //运行时，Unity会根据具体设置选择与之匹配的变体来使用

## 局部Shader关键字

声明局部关键字有两种方式:

>   #pragma shader_feature 或 #pragma multi_compile 来声明关键词:
>   1-1.#pragma shader_feature 关键词1 关键词2 关键词3....
>       作用：
>       该编译指令声明的关键字，只有关键词启用时才会生成对应Shader变体
> 	  编译更快，Shader文件更小，适用开关功能较少的场景
>
>   1-2.#pragma multi_compile 关键词1 关键词2 关键词3.... 
>       作用：
>       该编译指令声明的关键字，不管是否启用都会生成对应Shader变体
> 	   编译更长，Shader文件更大，适用需要完整覆盖的功能
>
> 关键词命名规则
> 通常使用大写字母和下划线分隔(_大写单词_大写单词...)
> 比如：_Test_Keyword

## Shader中的关键字

Shader中的关键字可以分为2种

> 1.全局关键字
> Unity自带的关键字，所有Shader中共享
> 可以在C#代码中通过
> Shader.EnableKeyword("全局关键字名")
> Shader.DisableKeyword("全局关键字名")
> 来控制关键字的启用和禁用
>
> 2.局部关键字
> 只在特定的Shader中有效，不会影响其他Shader
> Unity更推荐使用局部关键字以减少关键字冲突问题
> 可以在C#代码中通过
> 材质球.EnableKeyword("局部关键字名")
> 材质球.DisableKeyword("局部关键字名")
> 来控制关键字的启用和禁用

## ToggleDrawer

作用：

> 将float数据以开关的形式在材质属性面板上显示
> 数值只能设置为0或1, 0为关闭, 1为开启
>
> 使用场景：
> 1.开启或关闭某个特效（比如是否启用边缘）
> 2.切换某些功能（比如是否使用纹理颜色）
> 3.控制条件分支逻辑
> 等等
>
> 用法：
> 在属性语句块中声明属性时
> 在属性前加上[Toggle]或[Toggle(自定义名称)]
> [Toggle]_属性名("属性名", Float) = 0或1

### ToggleDrawer关联关键字

ToggleDrawer可以和关键字编译指令结合使用
达到在材质面板中通过Toggle禁用启用关键字的效果
从而切换功能或者特效等
它可以让开发者在材质球的Inspector窗口中通过简单的复选框启用或者禁用关键字

使用方式：
1.ToggleDrawer和关键词绑定
  当我们使用Toggle定义一个Float属性时
  Unity会自动根据属性值设置全局关键词
  举例：
  [Toggle]_ShowTex("ShowTex", Float) = 0或1
  默认生成的全局关键词为 _SHOWTEX_ON（勾选时为1时激活）
  我们也可以利用Toggle自定义关键词名[Toggle(自定义关键词名)]

2.关键词连接
  可以使用
  #pragma shader_feature 或 #pragma multi_compile 来关联关键词
  当我们在材质面板切换Toggle时，Unity会启用或禁用对应的关键词，触发对应的Shader变体

注意：编译指令必须与ToggleDrawer的关键词一致，才能正确切换功能

## EnumDrawer与keywordEnumDrawer类

### EnumDrawer类的使用

- 作用：

  > EnumDrawer是Unity自带的继承自MaterialPropertyDrawer(材质属性绘制器) 的类
  > 使用它修饰属性，可以让该属性在Inspector窗口中显示一个下拉列表，供用户选择
  > 使用方式：
  > [Enum(显示名1, 值1, 显示名2, 值2, ...)] 属性名("显示名称", Float) = 默认值
  >
  > 即在inspector面板中显示为“显示名1”，就代表该属性为值1。

### keywordEnumDrawer类的使用

- 作用：

  > KeywordEnumDrawer同样是Unity自带的继承自MaterialPropertyDrawer(材质属性绘制器) 的类
  > 主要使用它和关键词建立联系
  > 使用方式：
  > [KeywordEnum(显示名1, 显示名2...)] 属性名("显示名称", Float) = 0
  > 当我们使用它是，会自动生成对应关键字
  > _属性名_显示名1、_属性名_显示名2....

## PowerSliderDrawer和IntRangeDrawer类

### PowerSliderDrawer的使用

- 作用：

  > PowerSliderDrawer是Unity自带的继承自MaterialPropertyDrawer(材质属性绘制器) 的类
  > 使用它修饰属性，可以让该属性在Inspector窗口中显示为一个指数滑块
  > 相比普通的线性滑块，它可以更方便的调整那些变化范围较大、非线性分布的参数
  >
  > 使用方式：
  > [PowerSlider(指数)] 属性名("显示名称", Range(最小值, 最大值)) = 默认值
  >
  > 比如
  > 当属性的值范围较大，但其效果对某些特定范围特别敏感时，可以通过 PowerSlider 进行更直观的调整，当滑块在中间位置时，属性的值为0.5的指数次方

### IntRangeDrawer类使用

- 作用：

  > IntRangeDrawer同样是Unity自带的继承自MaterialPropertyDrawer(材质属性绘制器) 的类
  > 使用它修饰属性，可以让该属性在Inspector窗口中显示为一个整数范围滑块
  >
  > 使用方式：
  > [IntRange] 属性名("显示名称", Range(最小值, 最大值)) = 默认值

## 属性特性

- 什么是属性特性？

  > 所谓的属性的特性
  > 就是在属性前加上一些类似特性的限制
  > 让属性在Inspector窗口中进行 有限制的显示 或者 特殊的布局显示

- 常用的限制特性

  > [HideInInspector]
  > 可以添加到 任意 属性前，使属性在材质面板上隐藏
  >
  > [NoScaleOffset]
  > 添加到 2D纹理贴图 属性前，可以让其在材质面板上隐藏纹理Tiling和Offset选项
  >
  > [Normal]
  > 添加到 2D纹理贴图 属性前，可以检测关联的纹理贴图是否为法线贴图，如果不是法线，会弹出修复提示
  >
  > [HDR]
  > 添加到 2D纹理贴图 或者 颜色 属性前，可以时属性开启高动态范围（HDR）效果，使数值突破1的限制
  > 常用与自发光属性

- 常用的装饰性特性

  > [Space] 或[Space(数值)]
  > 可以在某一个属性前添加一个空白行
  > 如果填入数值，可以添加对应行数的空白行
  >
  > [Header(文本标题)]
  > 可以在材质属性面板上添加标题文字

# 表面着色器

- 什么是表面着色器：

> 表面着色器（Surface Shader）是Unity自己创造的一种着色器代码类型
> 它的本质是对顶点 / 片元着色器的一层封装
> 它需要的代码量很少，很多工作都帮助我们去完成了
> 但是缺点是渲染的消耗较大，可控性较低
> 它的优点在于，它帮助我们处理了很多光照细节，我们可以直接使用而无需自己计算实现光照细节
>
> 我们可以在创建Shader时，选择创建Standard Surface Shader
> 通过观察该Shader文件的内部结构，你会发现
> 着色器相关代码被放在SubShader语句块中（并非Pass）的 CGPROGRAM 和 ENDCG 之间
>
> 表面着色器的特点就是
> 1.直接在SubShader语句块中书写着色器逻辑
> 2.我们不需要关心也不需要使用多个Pass，每个Pass如何渲染，Unity会在内部帮助我们去处理
> 3.可以使用CG或HLSL两种Shader语言去编写Shader逻辑
> 4.代码量较少，可控性较低，性能消耗较高
> 5.适用于处理需要和各种光源打交道的着色器（主机、PC平台时更适用，移动平台需要考虑性能消耗）

- 作用：

> 表面着色器实际上就是在顶点 / 片元着色器的基础上进行了一次封装,
> 在处理光照、阴影、反射、折射等等效果时，简化了繁琐的计算流程
> 我们不需要自己去处理这些内容，Unity内部会自动帮助我们进行计算

因此在使用了表面着色器shader的物体，会受到光照、阴影、雾效等等相关的效果

- 表面着色器和顶点 / 片元着色器的区别：

> 表面着色器中没有显示的Pass了
> 而其中最为关键的几个部分为：
> 1.编译指令
> 2.结构体
> 3.自定义函数
>
> 当我们编写完表面着色器后，Unity会自动将其编译为顶点 / 片元着色器
> 会将光照处理、反射、折射、阴影、雾效等等相关计算代码自动加入

## 编译指令

- 构成

  > #pragma surface 表面函数名 光照模型 可选额外参数
  > 它是又4个部分
  >
  > 1.固定部分 #pragma surface  ,指明该编译指令是用于表面着色器的
  > 2.表面函数名  
  > 3.光照模型
  > 4.可选额外参数

### 表面函数名部分

表面函数名可以随意取名，但是需要在后面的代码中有对应名字的函数。

函数参数有三种固定格式：

> 1. void 表面函数名(Input IN, inout SurfaceOutput o)
> 2. void 表面函数名(Input IN, inout SurfaceOutputStandard o)
> 3. void 表面函数名(Input IN, inout SurfaceOutputStandardSpecular o)
> 其中 Input 为输入结构体，其中可以得到各种表面属性
> SurfaceOutput、SurfaceOutputStandard 和 SurfaceOutputStandardSpecular
> 是Unity内置的写好的用于输出的结构体，他们分别用于不同的工作流，可以配合不同的光照模型使用
> 我们之后就可以利用Input结构体中的数据进行计算，计算得到的结构赋值给输出结构体o中的成员
> 之后会自动传递给光照函数进行下一步计算（如果我们不自定义，Unity会自动生成计算代码）

### 光照模型部分

该部分可以使用内置的，也可以自定义，内置的如下：

> Unity内置了基于物理的光照模型函数 Standard 和 StandardSpecular
> 还有简单的非基于物理的光照模型函数 Lambert 和 BlinnPhong
>
> 我们可以直接填写他们来应用对应的光照计算

自定义光照模型：

> 不依赖视角的光照模型，比如漫反射
> half4 Lighting自定义名字(SurfaceOutput s, half3 lightDir, half atten)
> 依赖视角的光照模型，比如高光反射
> half4 Lighting自定义名字(SurfaceOutput s, half3 lightDir, half3 viewDir, half atten)
> 然后只需要在光照模型处填写 自定义名字 即可
> 就会自动调用函数中的逻辑来处理光照相关逻辑了

### 可选额外参数部分

可选额外参数包含了很多非常有用的指令类型，该指令可使用多个
我们着重提及几个可选参数：

> 1.自定义顶点修改函数 vertex: 顶点函数名,这样写后就可以在下方定义如下的顶点着色器函数
>   void 顶点函数名(inout appdata_full v)
> 2.最终颜色修改函数 finalcolor: 自定义最终颜色修改函数名
>   void 自定义最终颜色修改函数名(Input IN, SurfaceOutput o, inout fixed4 color)
> 3.阴影相关
>   addshadow 为一些进行了顶点动画、透明度测试的物体显示的进行阴影投射，避免通过FallBack无法准确处理
>   fullforwardshadows 在前向渲染路径中支持所有光源类型和阴影
>   noshadow 禁用阴影
> 4.透明相关
>   alphatest: 变量名 利用它可以使用指定名字的变量来剔除不满足条件的片元
> 5.光照
>   noambient 不使用任何环境光和光照探针
>   novertexlights 不使用任何逐顶点光照
>   noforwardadd 去掉所有前向渲染中的额外pass，只会支持一个逐像素平行光，其他光源按照逐顶点huoSH来计算
>   nofog 关闭雾效处理
>   nolightmap 关闭光照烘焙处理
> 6.控制代码生成
>   默认情况下，表面着色器自动生成的代码包含前向渲染路径、延迟渲染路径使用的Pass
>   这会让Shader文件较大，如果我们明确表面着色器只会在某些渲染路径中使用
>   可以使用
>   exclude_path: deferred(排除延迟渲染路径)
>   exclude_path: forward（排除前向渲染路径）
>   exclude_path: prepass（排除预通道渲染路径）
>   来明确告诉Unity，不需要为某些渲染路径生成代码

## 表面函数

表面函数有如下三种：

1. void 表面函数名(Input IN, inout SurfaceOutput o)
2. void 表面函数名(Input IN, inout SurfaceOutputStandard o)
3. void 表面函数名(Input IN, inout SurfaceOutputStandardSpecular o)

其中参数有两个，Input结构体和SurfaceOutput（或SurfaceOutputStandard 、SurfaceOutputStandardSpecular ） 结构体，Input是自定义的，后者是Light.cginc中系统定义好的。

### Input结构体

作用：它负责向`表面`函数传递纹理坐标、空间位置、视角方向等渲染所需的基础数据，变量名需严格匹配 Unity 的默认规则，才能被自动赋值，而无需再计算。

```C#
//纹理坐标类
float2 uv_<纹理属性名>//（如_MainTex、_BumpMap，自动获取对应的UV坐标）

//世界空间数据类
float3 worldPos		//：当前像素的世界空间位置（常用于渐变着色、基于位置的效果）
float3 worldNormal	//：当前像素的世界空间法线（默认未归一化，需手动加normalize()）
float3 worldRefl	//：当前像素的世界空间反射方向（需配合反射效果使用）
    
float3 viewDir		//：当前像素到摄像机的视角方向（世界空间下），常用于边缘光、菲涅尔效果等。
float4 screenPos	//：当前像素的屏幕空间坐标（用于屏幕纹理采样，如GrabPass效果）
float3 tangent/float3 binormal	//：当前像素的切线空间切线 / 副法线方向（Unity 通常自动处理切线空间转换，较少直接使用）
```

### SurfaceOutput结构体

```c#
//SurfaceOutput结构体（在Unity内置文件 Lighting.cginc 中声明）
//当我们在编译指令中使用 Lambert 和 BlinnPhong 光照模型时，就需要使用该结构体
//struct SurfaceOutput
//{
//    fixed3 Albedo;    //漫反射
//    fixed3 Normal;    //切线空间法线
//    fixed3 Emission;  //自发光：一般Unity会在片元着色器最后输出前 在输出颜色上直接叠加自发光颜色
//    half Specular;    //镜面反射指数，范围0~1
//    fixed Gloss;      //镜面反射强度
//    镜面相关的两个参数，如果使用了BlinnPhong光照模型
//    会使用该公式计算高光反射强度：float spec = pow(nh, s.Specular*128) * s.Gloss;
//    fixed Alpha;      //透明通道：如果开启了透明度的话，会用该值和颜色进行混合
//}

//SurfaceOutputStandard结构体（在Unity内置文件 UnityPBSLighting.cginc 中声明）
//当我们在编译指令中使用 Standard 光照模型时，就需要使用该结构体
//我们一般称它为金属工作流输出结构体
//struct SurfaceOutputStandard
//{
//    fixed3 Albedo;    //漫反射
//    fixed3 Normal;    //切线空间法线
//    fixed3 Emission;  //自发光
//    half Metallic;    //0表示非金属，1表示金属
//    half Smoothness;  //0表示最粗糙，1表示最光滑
//    half Occlusion;   //环境光遮蔽，默认为1
//    fixed Alpha;      //透明通道      
//}

//SurfaceOutputStandardSpecular结构体（在Unity内置文件 UnityPBSLighting.cginc 中声明）
//当我们在编译指令中使用 StandardSpecular 光照模型时，就需要使用该结构体
//我们一般称它为高光工作流输出结构体
//struct SurfaceOutputStandardSpecular
//{
//    fixed3 Albedo;    //漫反射
//    fixed3 Normal;    //切线空间法线
//    fixed3 Emission;  //自发光
//    half Smoothness;  //0表示最粗糙，1表示最光滑
//    half Occlusion;   //环境光遮蔽，默认为1
//    fixed Alpha;      //透明通道      
//}
```

