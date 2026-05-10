

# 一.camera相关知识

### 1、 基础渲染与清除设置   

- **Clear Flags（清除标志）**：决定相机渲染时，如何处理上一帧残留的画面。常见选项如 `Skybox`（用天空盒填充背景）、`Solid Color`（纯色填充）、`Depth Only`（仅清理深度缓存，用于多相机叠加）等，控制画面“底色”的生成逻辑。

==注==：当场景上需要两个相机叠加显示，那么最上层的相机一定需要处于“Clear Flags”的“Depth Only”，这样使最上层相机显示画面中的物体，且背景为空。否则最上层摄像机会覆盖其它摄像机画面。

- **Background（背景）**：搭配 `Clear Flags` 使用，若选 `Solid Color`，可在此设置纯色背景；若选 `Skybox`，背景由天空盒材质决定（但该选项仍保留颜色 fallback 作用 ）。  

- **Culling Mask（剔除遮罩）**：筛选相机“看得到”的物体层（Layer）。比如只想渲染角色层、忽略 UI 层，就通过勾选/取消层，控制场景中哪些物体参与该相机的渲染，实现多相机分工（如主相机+UI 相机）。  

### 2、投影与视角控制   

- **Projection（投影模式）**：分 `Perspective`（透视投影，模拟人眼“近大远小”，适合 3D 场景）和 `Orthographic`（正交投影，无透视变形，无近大远小效果，常用于 2D 或俯视角 3D 场景，如策略游戏地图）。 

- **FOV Axis（视野轴向）**：仅在 `Perspective` 模式下生效，选 `Vertical` 则通过垂直方向的角度（`Field of View`）定义视野范围；选 `Horizontal` 则以水平角度为准，适配不同画面比例需求。

- **Field of View（视野范围，即摄像机发出的四棱锥范围）**：`Perspective` 模式下，控制垂直方向的视野“开阔度”，值越大画面越“广角”，容易产生鱼眼效果；值越小则视野越窄，类似长焦镜头。

- **Physical Camera（物理相机）**：启用后，可模拟真实相机的参数（如焦距、光圈、传感器尺寸等），让镜头效果更贴近现实摄影，常用于影视级、拟真化项目。裁剪与视口

- ==**Clipping Planes（裁剪平面）**==：`Near`（近裁剪面）：相机最近能“看到”的距离，小于此值的物体会被裁剪（不渲染），过小将可能导致模型面穿插、渲染异常；     `Far`（远裁剪面）：相机最远能“看到”的距离，大于此值的物体会被裁剪，过大会增加渲染压力（需平衡可视范围与性能）。 

- **Viewport Rect（视口矩形）**：用 normalized 坐标（0~1 范围）定义相机画面在游戏窗口中的显示区域。比如 `X=0,Y=0,W=1,H=1` 是全屏显示；若设 `W=0.5` 则画面仅占窗口一半宽度，可实现分屏效果（多相机叠加）。  

### 3、渲染控制与高级选项 

- **Depth（深度值）**：多相机共存时，决定渲染顺序。`Depth` 小的相机先渲染，大的后渲染，后渲染的画面会覆盖/混合先渲染的（配合 `Clear Flags` 控制叠加逻辑），用于分层渲染（如背景相机 + 前景相机）。

- **Rendering Path（渲染路径）**：指定相机采用的渲染管线流程，如 `Use Graphics Settings`（跟随项目全局设置）、`Forward`（前向渲染，逐物体计算光照，简单场景常用）、`Deferred`（延迟渲染，先存光照信息再合并，适合多光源复杂场景）等，影响光照计算、性能表现。

- **==Target Texture（目标纹理）==**：可以在Assets中新建一个Render Texture，并赋值 `Render Texture`，相机会把画面渲染到 `Render Texture`中，而非直接输出到屏幕，常用于“画中画”（小地图、监控视角）、后期处理（把画面当素材二次加工 ）。

- ==**Occlusion Culling（ occlusion 剔除）**==：启用后，相机会基于场景烘焙的 occlusion 数据，自动跳过被遮挡、看不到的物体渲染，减轻性能压力（需提前烘焙 occlusion 数据才会生效 ）。简单来说就是，看不到的可以不渲染。==不开启该模式时被遮挡的物体依旧不会显示（因为未通过深度测试），但会消耗性能（CPU 发起 Draw Call）==。

- **HDR、MSAA**：    - `HDR`（高动态范围）：启用后支持更大亮度范围、更丰富色彩细节，适合光照复杂、追求视觉品质的场景，但会增加性能开销；    - `MSAA`（多重采样抗锯齿）：抗锯齿技术，减少画面边缘“锯齿”，`Use Graphics Settings` 表示跟随项目全局抗锯齿配置，也可单独指定采样级别（性能与画质的平衡选项 ）。

- **Allow Dynamic Resolution（允许动态分辨率）**：启用后，引擎可根据性能压力自动调整渲染分辨率，平衡画质与帧率（比如掉帧时临时降低分辨率保流畅 ）。

- **Target Display（目标显示）**：多显示器输出时，指定相机画面输出到哪台显示器，一般单屏项目选 `Display 1` 即可。    这些参数共同控制相机的渲染行为、视角范围、性能开销，是 Unity 中调整场景“视觉呈现”和“渲染效率”的核心配置，根据项目需求（2D/3D、性能优先/画质优先等）灵活组合就能实现不同效果啦～

## 2）、Camera相关脚本

```c#
//得到场景内的主摄像机
print(Camera.main.name);
//获取摄像机的数量
print(Camera.allCamerasCount);
//得到所有摄像机
Camera[] cameras = Camera.allCameras;

//可以使用Camera.main.**来获取camera组件内的各个变量
Camera.main.useOcclusionCulling = false;
Camera.main.depth = 0;
```

### 5、屏幕坐标的转换

```c#
//世界坐标转屏幕坐标,屏幕坐标原点在左下角（3D游戏物体头顶血条经常用到）
//屏幕坐标为2维向量，因此输出的v的z值为屏幕垂直方向上摄像机与transform.position的距离，无论this是否在摄像机视角内
Vector3 v = Camera.main.WorldToScreenPoint(this.transform.position);
print(v);

//屏幕坐标转世界坐标
Vector3 v1 = Input.mousePosition;
v1.z = 5;
qiu.transform.position = Camera.main.ScreenToWorldPoint(v1);
```

# 二、Light组件相关

   ### 1、基础类型与范围控制   

- **==Type（灯光类型）==**：    决定灯光的“照射形态”，常用选项：    
  - `Spot`（聚光灯 ）：类似舞台射灯，呈锥形照射，有明确的照射方向、范围（`Range`）和角度（`Spot Angle`），适合模拟手电筒、车灯等定向光源。    
  -  `Directional`（平行光 ）：无衰减、方向统一的光源，类似太阳光，可照亮整个场景（不受距离影响），常作为全局光照的主光源。
  - `Point`（点光源 ）：从一个点向四周均匀照射，像灯泡，有 `Range`（照射半径），超出范围的物体不会被照亮，适合模拟台灯、篝火等。    
  -  `Area`（区域光 ）：仅在烘焙光照时生效（需配合光照烘焙），从一个矩形/圆形区域发光，能产生更自然的软阴影，适合室内布光（但实时渲染开销大，一般烘焙用 ）。 
-  ==**Range（照射范围）**==：    对 `Spot`（聚光灯）、`Point`（点光源）生效，定义灯光“能照多远”。值越大，光照覆盖的空间范围越广，超出此范围的物体不会被该灯光直接照亮（平行光无此参数，因为是“无限远”照射 ）。   
-  ==**Spot Angle（聚光灯角度）**==：    仅 `Spot`（聚光灯）生效，控制锥形照射区域的“开口大小”。值越小，光束越集中（类似手电筒强光）；值越大，照射范围越宽（类似舞台泛光灯 ）。    

### 2、颜色与光照模式   

- **Color（颜色）**：    定义灯光的“基础颜色”，直接影响场景中物体被照亮后的色调（比如红色灯光会让白色墙面显红 ），可通过拾色器或数值（RGB、HSV）调整。   
- **Mode（光照模式）**：    决定灯光参与“实时渲染”还是“烘焙光照”，核心选项：    
  - `Baked`（烘焙 ）：灯光效果会被预处理（烘焙）到光照贴图里，运行时不再实时计算，适合静态场景（如室内建筑），性能开销极低，但无法照亮动态物体。 
  -  `Realtime`（实时 ）：灯光效果逐帧实时计算，能动态照亮场景中物体（包括移动的模型），但性能开销高，适合需要动态光影的玩法（如角色手电筒、实时变化的灯光 ）。  
  -  `Mixed`（混合 ）：兼顾烘焙与实时，静态物体用烘焙光照，动态物体用实时计算，平衡画质与性能，适合半动态场景（如白天静态场景 + 动态角色 ）。    

### 3、光照强度与间接光

- **Intensity（强度）**：    控制灯光“有多亮”，值越大，直接照亮的区域越亮。不同灯光类型对强度的“敏感度”有差异（比如平行光强度 1 可能比点光源强度 1 更亮，需根据场景微调 ）。   

- **Indirect Multiplier（间接光倍增）**：    控制灯光“间接反射光”的强度。现实中，光线会在物体表面反射（比如红墙会反射红光到周围），此参数放大/缩小这种间接光的影响，让场景光照更自然（需配合全局光照烘焙或实时 GI 生效 ）。   

 ### 4、阴影与细节控制   -

-  **Shadow Type（阴影类型）**：    决定灯光是否投射阴影、以及阴影的“软硬”效果：    
  - `No Shadows`（无阴影 ）：灯光不产生阴影，性能最高，适合追求效率或不需要阴影的场景。    
  -  `Hard Shadows`（硬阴影 ）：阴影边缘清晰锐利，计算开销较低，类似阳光直射的阴影效果。   
  -  `Soft Shadows`（软阴影 ）：阴影边缘渐变、柔和，更贴近现实（比如室内灯光阴影），但性能开销比硬阴影高，需平衡画质与性能。   

- **Baked Shadow Radius（烘焙阴影半径）**：    仅对烘焙灯光（`Mode: Baked`）生效，控制烘焙后阴影边缘的“模糊程度”。值越大，阴影边缘越柔和，适合模拟真实的间接光阴影（需重新烘焙光照才会生效 ）。    

### 5、特效与附加功能

- **Draw Halo（绘制光晕）**：    启用后，灯光周围会显示一个“光晕特效”（类似现实中强光的散光），纯视觉装饰效果，不影响实际光照计算，适合强调光源位置（如灯泡、太阳 ）。   

- **Cookie（Cookie 贴图）**：    给灯光添加一张“遮罩贴图”，让光照形状变成贴图的黑白图案（白亮、黑不亮 ）。比如聚光灯贴“窗户纹理”，能投射出窗户阴影，常用于模拟投影、图案光效（需先拖入 `Cookie` 贴图资源 ）。 
-  ==**Flare（耀斑特效）**==：    关联一个 `Flare` 资源（类似镜头光晕），当摄像机看向灯光时，会显示炫光特效（比如太阳的镜头耀斑），增强真实感，可在下拉框选预设或自定义 `Flare`。==注意==：摄像机需要加上FlareLater组件才能看到耀斑
-  **Render Mode（渲染模式）**：    控制灯光的渲染优先级，一般选 `Auto`（自动）即可；特殊场景（如性能优化）可手动指定 `Important`（强制高优先级，确保光照计算）或 `Not Important`（低优先级，降低开销 ）。 
-  **==Culling Mask（剔除遮罩）==**：    和相机的 `Culling Mask` 逻辑类似，决定“哪些层（Layer）的物体能被该灯光照亮/投射阴影”。比如只想让“角色层”被照亮，就勾选对应层，实现灯光对物体的“选择性照亮”。    这些参数组合起来，能精准控制场景的光照氛围、阴影效果、性能开销，是 Unity 中实现“真实感光影”或“风格化光照”的核心配置～根据项目需求（写实、卡通、性能优先等）调整，就能让场景“亮”出想要的效果啦 。

# 三、碰撞检测

- 碰撞或触发基本条件：两个物体都要有collider组件，至少一个rigidbody

## 1、网格碰撞器

- 在使用网格碰撞的物体，使用Rigidbody组件时必须要勾选“convex”选项

## 2、Wheel Collider（轮胎碰撞器）

- 添加轮胎喷撞器的物体一定要有一个具有刚体组件的父物体

# 四、音频

1. **Force To Mono**（强制转换为单声道）

- 将立体声音频强制合并为单声道。
- 好处：减小文件大小，适用于环境音、非方向性音效。
- 勾选后将忽略左右声道差异。

------

2. **Normalize**（规范化）

- 对音频进行**归一化处理**，自动提升音量峰值到接近最大音量（不失真）。
- 防止导入音量太低或差距大。

------

3. **Load In Background**（后台加载）

- 若勾选，音频会在后台异步加载，不阻塞主线程。
- 常用于大型音乐文件或动态加载场景。

------

4. **Ambisonic**

- 启用**Ambisonic（全向环绕音效）**支持，适用于 VR/360° 音频。
- 需配合 Audio Ambisonic Decoder 使用。

------

###  中间部分：平台设置标签页

选中的为 “Default” 标签页，代表默认导入平台设置（适用于所有平台，除非另设 iOS/Android）。

------

5. *Load Type*

- 当前值：`Decompress On Load`
- 定义音频加载策略：
  - **Decompress On Load**：加载时解压，音频常驻内存，占用较多内存，但播放快（适合短音效）。
  - **Compressed In Memory**：压缩状态保留，播放时解压，占用少，播放时稍慢。
  - **Streaming**：从磁盘流式加载，适合大型音频，如背景音乐（只对 `.ogg`、`.mp3` 支持）。

------

6. **Preload Audio Data**

- 是否在场景加载时立即加载音频数据。
- 若不勾选，则播放前才加载，可能造成第一次播放延迟。

------

7. **Compression Format**

- 当前值：`Vorbis`
- 音频压缩格式：
  - **PCM**：无损未压缩，体积大，播放稳定（常用于BGM）。
  - **ADPCM**：轻量压缩，适合语音。
  - **Vorbis**：有损压缩，质量可调，体积小（常用于配乐）。

------

8. **Quality**

- 当前值：`100`
- 仅对 Vorbis 格式有效。
- 表示压缩音质，范围 0～100（越高越好，文件也越大）。

------

9. **Sample Rate Setting**

- 当前值：`Preserve Sample Rate`
- 控制导入后的采样率处理方式：
  - **Preserve Sample Rate**：保持原始采样率（推荐高质量使用）。
  - **Optimize Sample Rate**：Unity 自动调整采样率以平衡性能。
  - **Override Sample Rate**：手动指定采样率（可选 22kHz、44kHz 等）。

------

10. **Original Size / Imported Size / Ratio**

- 原始大小：**1.9 MB**
- 导入后大小（压缩后）：**1.7 MB**
- 压缩率：**90.59%**
  - 表示 Vorbis 格式在质量为 100 的情况下压缩后依旧节省了部分空间。

你上传的图片显示了 Unity 编辑器中一个游戏对象的音频组件配置。下面是对图中所有组件的详细解释，帮助你理解各部分的作用：

------

## 二）、Audio Source（音频源组件）

这是 Unity 中用于播放音频的组件，挂载在需要发出声音的游戏对象上。

1. **AudioClip**

- 说明：这是实际要播放的音频文件（`.wav`, `.mp3` 等）。此处的音频是蜜蜂嗡嗡声的循环音效。

2. **Output**

- #### 一般用不到

- 显示为：`Maste说明：音频输出的目标混音器（Audio Mixer）组，通常用于后期处理或统一管理音效。

3. **Mute**

- 是否静音。选中后不会播放任何声音（但仍会运行）。

4. **Bypass Effects**

- 绕过所有添加的音效滤镜（如混响、EQ 等）。

5. **Bypass Listener Effects**

- 绕过由 Audio Listener 施加的效果（例如空间效果）。

6. **Bypass Reverb Zones**

- 忽略场景中设置的混响区（Reverb Zones）。

7. **Play On Awake**

- 选中：游戏对象激活时就自动播放音频。

8. **Loop**

- 选中：音频播放完后会循环播放（非常适合环境音，比如风声、嗡嗡声等）。

9. **Priority**

- 数值范围：0（最高）- 256（最低）
- 优先级高的音频在声音资源受限时优先播放，适用于大量音频对象场景（如 RTS 游戏）。

10. **Volume**

- 音量大小（0~1）。

11. **Pitch**

- 音高，播放的快慢，1 为正常速度，>1 为加快，<1 为减慢。调节后会让音频听起来更高或更低。

12. **Stereo Pan**

- -1（完全左声道）到 1（完全右声道）。用于平衡立体声。

13. **Spatial Blend（空间混合）**

- 0（2D 音效）到 1（3D 音效）
- 此例中是 3D 音效，表示音效会根据位置变化而产生空间听感。

14. **Reverb Zone Mix**

- 设置音频受混响区域影响的程度（0~1）。

==一个场景只能拥有一个Audio Listener==

# 五、动画

## 1、Animation窗口：

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251217193130924.png" alt="image-20251217193130924" style="zoom:50%;" />

## 2、创建动画

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251217194039398.png" alt="image-20251217194039398" style="zoom:50%;" />

设置动画：

曲线模式的作用是可以控制动画的变化速度
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251217202152423.png" alt="image-20251217202152423" style="zoom:50%;" />

## 3、动画的Inspector窗口

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251217202507359.png" alt="image-20251217202507359" style="zoom:50%;" />

在Inspector窗口的右上角三个点，点击切换到debug界面，可以修改每秒的帧率。

## 4、Animation 组件与Animator组件的区别

- Animation 组件：变量作用（旧动画系统，直接控制动画剪辑）

  > Animation：显示 “None (Animation Clip)”，用于指定组件默认播放的单个动画剪辑（AnimationClip），当前未选择任何剪辑。
  >
  > Animations：下方显示 “List is Empty”，是该组件管理的动画剪辑列表，可通过右侧 “+/-” 添加 / 删除多个动画剪辑，当前列表为空。
  >
  > Play Automatically：已勾选，控制 “组件启用时，是否自动播放默认的 Animation 剪辑”（勾选则启动后自动播，取消则需代码触发播放）。
  >
  > Animate Physics未勾选，控制动画的更新时机：勾选后，动画会跟随物理系统的更新节奏播放（适合需要和物理交互的动画，比如物体碰撞时的动画）。
  >
  > Culling Type当前选 “Always Animate”，是动画的 “裁剪模式”：选择该选项时，即使物体不在相机视野内，动画也会持续播放（不暂停以节省性能）。

Animation 组件常用API：

```c#
Animation anim = GetComponent<Animation>();
anim.Play(string clipName = null)//播放指定动画（无参数则播放默认clip），对应截图中Play Automatically的 “自动播放” 逻辑（代码手动触发）。
anim.Stop()//停止所有动画播放。
anim.CrossFade(string clipName, float fadeLength)//渐变切换到目标动画（fadeLength是过渡时间），用于多动画混合。
```

- Animator组件:：变量作用（新 Mecanim 系统，基于状态机）

  > 1. Controller:显示 “+ Cube”，用于关联动画控制器（Animator Controller）（动画状态机的核心文件），当前关联了名为 “Cube” 的控制器（也可能是暂未完全配置）。
  > 2. Avatar:显示 “None (Avatar)”，Avatar 是人形动画的骨骼映射模板（仅用于角色动画，匹配模型骨骼与动画骨骼），当前未设置。
  > 3. Apply Root Motion未勾选，控制 “动画本身的位移 / 旋转（根运动）是否影响物体的 Transform”：勾选后，动画里的移动会带动物体实际位置 / 旋转变化（比如角色走路动画的位移会让角色真的移动）。
  > 4. Update Mode当前选 “Normal”，是动画的更新时机：“Normal” 表示动画跟随 Unity 的帧更新节奏播放（和游戏逻辑帧同步）。
  > 5. Culling Mode当前选 “Always Animate”，同 Animation 组件的裁剪模式：物体不在相机视野内时，动画也会持续播放。
  > 6. 下方统计（Clip Count 等）是当前关联的 Animator Controller 中包含的资源统计（动画剪辑数、曲线数等），当前数值为 0 说明控制器内还未添加动画资源。

## 5、动画触发事件

以上教程中有关按钮点击后会添加事件，拖动事件在动画播放帧中的某一位置，在动画播放到该位置时就会触发该事件。该事件可以关联某一函数并且可以调整参数的输入。
![image-20251217215329627](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251217215329627.png)

## 6、Animator Controller动画控制器

新建Animator时会自动创建动画控制器，并自动关联。

- Layers：动画层级页，为动画添加更多的层级，层级权重高的动画播放会覆盖层级低的
- Parameters: 动画切换条件页面
  ![](C:\Users\Oilcake\Pictures\Screenshots\屏幕截图 2025-12-18 104045.png)

网格化布局区域：
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251218104546484.png" alt="image-20251218104546484" style="zoom:50%;" />

# 六、ScriptableObject

- 在编辑器模式下会持久化数据，但是在打包发布后不会持久化数据
- 继承自ScriptableObject的脚本创建的数据文件和其它资源文件使用完全相同（如音频资源文件，视频资源文件等等）
- ScriptableObject 生成的数据文件（.asset 文件）中，能在 Unity 编辑器 Inspector 面板中可视化修改、且修改后能被持久化保存的项，**必须是字段**，而非属性、方法等其他成员。

## ScriptableObject的非持久化数据

如下所示，使用ScriptableObject.CreateInstance  <Mydata>()动态创建了一个Mydata类型的数据文件data，其中Mydata为继承自ScriptableObject的类。

此时data不会继承Mydata脚本中字段的默认值。
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251223160602013.png" alt="image-20251223160602013" style="zoom:50%;" />

## 利用Json结合ScriptableObject实现数据持久化方案

- 利用Json结合ScriptableObject存储数据
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251223161926855.png" alt="image-20251223161926855" style="zoom:50%;" />

- 利用Json结合ScriptableObject读取数据

  其中使用JsonUtility.FromJsonOverwrite将序列化字符串str覆盖data中的数据
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251223162310338.png" alt="image-20251223162310338" style="zoom:50%;" />

## 单例模式化的数据获取

- 先定义如下形式的数据类定义只读的全局变量，然后只需要子类继承自该基类，在其他类中不再需要去通过 public关联 和 资源动态加载，就可以直接访问子类中的字段（只适用于该ScriptableObject类只有一个同名的数据文件的情况下使用）

```c#
// Resources.Load<T>中只能T必须继承自Object，而ScriptableObject继承自Object，所以where T:ScriptableObject
public class SingleScriptableObject<T> :ScriptableObject where T:ScriptableObject
{
    private static T instance;

    public static T Instance
    {
        get
        {
            //如果为空 首先应该去资源路劲下加载 对应的 数据资源文件
            if (instance == null)
            {
                //我们定两个规则
                //1.所有的 数据资源文件都放在 Resources文件夹下的ScriptableObject中
                //2.需要复用的 唯一的数据资源文件名 我们定一个规则：和类名是一样的
                instance = Resources.Load<T>("ScriptableObject/" + typeof(T).Name);
            }
            //如果没有这个文件 为了安全起见 我们可以在这直接创建一个数据
            if(instance==null)
            {
                instance = CreateInstance<T>();
            }
            //甚至可以在这里 从json当中读取数据，但是我不建议用ScriptableObject来做数据持久化

            return instance;
        }
    }
}
```

```c#
public class TestData : SingleScriptableObject<TestData>
{
    public int i;
    public bool b;
}

public class Lesson8 : MonoBehaviour
{
    // Start is called before the first frame update
    void Start()
    {
        #region 知识点一 为什么要单例模式化的获取数据
        //对于只用不变并且要复用的数据
        //比如配置文件中的数据
        //我们往往需要在很多地方获取他们
        //如果我们直接通过在脚本中 public关联 或者 动态加载
        //如果在多处使用，会存在很多重复代码，效率较低
        //如果我们将此类数据通过单例模式化的去获取
        //可以提升效率，减少代码量
        #endregion

        #region 知识点二 实现单例模式化获取数据
        //知识点
        //面向对象、单例模式、泛型等等

        //我们可以实现一个ScriptableObject数据单例模式基类
        //让我们只需要让子类继承该基类
        //就可以直接获取到数据
        //而不再需要去通过 public关联 和 资源动态加载
        print(TestData.Instance.i);
        print(TestData.Instance.b);
        #endregion

        #region 总结
        //这种基类比较适合 配置数据 的管理和获取
        //当我们的数据是 只用不变，并且是唯一的时候，可以使用该方式提高我们的开发效率
        //在此基础上你也可以根据自己的需求进行变形
        //比如添加数据持久化的功能，将数据从json中读取，并提供保存数据的方法
        //但是不建议大家用ScriptableObject来制作数据持久化功能
        //除非你有这方面的特殊需求
        #endregion
    }

    // Update is called once per frame
    void Update()
    {
        
    }
}
```

# 七、[System.Serializable]

[System.Serializable]作用是标记类、结构体或枚举，使其能够被**序列化**。

- 什么是序列化？

  > 在 Unity 中，序列化的核心作用是：让对象的字段能被 Unity 编辑器识别、显示在 Inspector 面板中，方便开发者可视化配置；同时确保这些配置的数据能在场景保存、运行时加载时被正确保存和恢复。

如下代码所示在ChestBlueprint数据文件类中有LootTable<GameObject> lootTable，在正常情况下，该类所生成的数据文件是无法在Inspector窗口直接显示出来lootTable的，但是因为类LootTable<T>加上了序列化标记，所以可以在ChestBlueprint生成的数据文件的Inspector窗口中直接拖动赋值lootTable中的Loot<T>[] lootTable数组。

```C#
[System.Serializable] // 使该类可在Unity编辑器中序列化，方便可视化配置
public class LootTable<T>
{
    //Loot<T>为带有掉落概率的掉落物类型
    public Loot<T>[] lootTable; // 存储战利品项的数组，每个元素包含物品及其掉落概率
}

//宝箱配置：ChestBlueprint（宝箱外观、掉落表）
public class ChestBlueprint : ScriptableObject
{
    public bool abilityChest = false;
    public Sprite closedChest;
    public Sprite openingChest;
    public Sprite openChest;
    public LootTable<GameObject> lootTable;
}
```

![image-20251226200251146](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251226200251146.png)

# 什么是MVC框架？

| 方面           | 非MVC（混合）        | MVC（分离）             |
| :------------- | :------------------- | :---------------------- |
| **代码组织**   | 一个类做所有事       | 职责清晰分离            |
| **可维护性**   | 修改一处可能影响多处 | 修改View不影响Model逻辑 |
| **可测试性**   | 难以单独测试         | 可独立测试Model和逻辑   |
| **团队协作**   | 容易冲突             | 可分工开发              |
| **复用性**     | 很难复用部分功能     | Model和View可独立复用   |
| **架构复杂度** | 简单快速上手         | 需要更多前期设计        |

# 性能优化相关：

**MipMap** 和 **LOD** 都是在“远处用更省的资源”，但它们优化的对象完全不同：

- **MipMap：优化“纹理（Texture）”**
- **LOD：优化“模型/渲染复杂度（Mesh/Renderer/Shader）”**

## MipMap 是什么？

MipMap 是一套**预先生成的纹理金字塔**：同一张贴图会生成多级缩小版本：

- Level0：原图 1024×1024
- Level1：512×512
- Level2：256×256
- …一直到 1×1

当物体离相机远、屏幕上这个贴图只占很少像素时，GPU 会自动采样更低分辨率的 mip 级别。

### MipMap 的目的

- **减少闪烁/摩尔纹（aliasing）**：远处细纹理不再抖动
- **提升采样效率**：远处用小 mip，缓存命中更好，带宽更省
- 代价：**显存增加**（通常多约 1/3 左右）

> 简单记：MipMap 是“贴图的 LOD”。

## 2) LOD 是什么？

LOD是通过在GameObject上添加LODGroup组件实现

LOD（Level of Detail）是你给一个物体准备多套“细节层级”：

- 近：高模 + 复杂材质 + 阴影
- 中：中模
- 远：低模 / billboard / culled

Unity 的 LOD Group 会根据距离或屏幕占比，在这些版本之间切换。

### LOD 的目的

- **减少三角面数**（顶点处理更省）
- **减少渲染成本**（更少 Renderer、更简单 Shader、更少阴影）
- 对场景里大量物体（树、建筑、敌人）非常有效

## 3）批处理

### 什么叫“批（Batch）”

一次 Batch 基本等价于一次 **Draw Call**（或一次 GPU 提交）。
 **合批**就是把原本需要多次提交的物体，变成更少的提交。

合批能发生的核心原因只有一个：

> **一批里所有物体用完全一致的渲染状态（Shader/Pass/材质参数/纹理/关键字/渲染队列/混合方式/光照与探针设置等），GPU 才能“一口气画完”。**

### 动态合批 Dynamic Batching

#### 1、使用前提（能不能合）

- **网格很小**（顶点数/顶点属性数量受到限制；Unity 会有阈值，太大就不合）
- **同一个材质（Material）+ 同一个 Shader Pass + 相同关键字/渲染状态**
- 通常要求 **不使用 SkinnedMeshRenderer**（骨骼网格一般不走动态合批）
- 很多情况下：对象变换不同没关系（动态合批就是为“不同 transform 的小物体”准备的）
- 在 **URP** 里必须在 Renderer/URP Asset 里 **开启 Dynamic Batching** 才会尝试；**HDRP 通常不支持动态合批**（常见项目主要靠 SRP Batcher/Instancing）。

#### 2、作用

- 降低 DrawCall（尤其是“很多很小的 MeshRenderer”时）
- 适合：小道具、碎片、简单装饰物等（但现代项目里越来越少依赖它）

#### 3、原理（底层怎么做）

- **CPU 在每帧把多个小网格“临时拼成一个更大的网格”**（把顶点变换到世界空间并写进一个临时缓冲）
- 然后对这个“合成后的大网格”发起一次绘制
- 本质是 **CPU 换 DrawCall**：用 CPU 做合并，减少 GPU 提交次数

#### 4、缺点

- **CPU 成本高**：每帧要拷贝/变换顶点，物体稍多反而更慢
- 对网格大小限制严格：稍复杂就合不了
- 很多现代渲染（URP/HDRP）里收益不如 **GPU Instancing / SRP Batcher**
- 容易因为小差异破批（导致你以为合了，其实没合）

#### 5、批处理中断（常见 break）

- **材质不同**（哪怕 Shader 一样）
- Shader 关键字/变体不同（例如 _NORMALMAP、_EMISSION）
- Pass 不同（额外的 ShadowCaster、DepthOnly 等也会分开算）
- 渲染队列不同（Opaque/Transparent 或排序变化）
- 光照/探针/阴影设置差异导致状态不同
- 顶点数超阈值/顶点属性太多（法线+切线+多 UV 等）

### 静态合批 Static Batching

#### 使用前提

- 物体必须是 **静态**（勾选 Static 中的 Batching Static，或整物体 Static）
- **不会移动/旋转/缩放**（一动就不再“静态”，也就失去静态合批意义）
- **同材质 + 同 Shader/Pass + 状态一致**
- 通常对 **光照贴图（Lightmap）**、探针设置要一致/可兼容（不同 lightmap 往往会拆）

#### 作用

- 大幅减少场景静态物体的 DrawCall（建筑、地面、墙体等）
- 对 CPU 提交压力下降明显

#### 原理（底层怎么做）

- 在加载时/构建时把多个静态物体 **按材质分组**，把它们的几何数据合并到更大的 VB/IB（顶点/索引缓冲）中
- 渲染时一次画一大块（同材质那块）
- 这属于 **合并几何（Geometry Batching）**：不是每帧拼，是预先拼好

#### 缺点

- **内存增加**：合批后通常会生成/缓存合并后的网格数据（可能比原始更占内存）
- **剔除粒度变粗**：一大块里只要有一部分可见，可能整块都要画（视引擎拆分策略而定）
- 静态合批和光照贴图等组合不当可能导致“本来能剔除的也画了”
- 对动态物体无效

#### 批处理中断（常见 break）

- 材质不同/Pass 不同/关键字不同
- **不同 Lightmap Index 或不同 ScaleOffset**（非常常见的破批点）
- 不同阴影投射模式、不同渲染队列
- 运行时改变 Renderer.material（生成材质实例）会破批
- 把静态物体移动（Transform 变了）——静态合批就没意义/可能失效

### GPU Instancing（GPU 实例化）

#### 使用前提（最重要）

- **同一个 Mesh + 同一个 Material**
- Shader 必须支持 Instancing（通常有 `#pragma multi_compile_instancing` 或 SRP 对应支持）
- 材质上勾选 **Enable GPU Instancing**
- 每个实例只能有“少量差异”通过 **实例数据**提供（比如每个物体不同的矩阵、颜色等，用 `MaterialPropertyBlock` 或 instanced 属性）

#### 作用

- 对“重复物体很多”的场景极强：草、树、子弹、敌人、道具……
- 显著减少 DrawCall，并且 **CPU 成本很低**（比动态合批更现代、更推荐）

#### 原理（底层怎么做）

- **Mesh 和 Material（Shader/Pass）完全相同**，那不同实例只能在两类数据上不同：
  1. **Per-instance 变换**（每个物体自己的 ObjectToWorld 矩阵）
  2. **Per-instance 参数**（颜色、随机数、风摆幅度、血量、UV 偏移……）

​		所以可以将这些不同类型的数据装进数组，统一发给GPU，GPU通过instanceID索引进行读取数组，然后计算渲染。

- API 语义类似：`DrawMeshInstanced` / `DrawIndexedInstanced`

#### 缺点

- 必须 Mesh+Material 完全一致，否则分批
- 透明物体因为排序问题往往很难大规模实例化（能做但更受限制）
- 如果你对每个物体都改成独立材质实例（`renderer.material`）会直接把 instancing 打碎
- 单批次实例数量有上限（不同平台/后端限制，Unity 会自动拆成多批）

#### 批处理中断（常见 break）

- **Material 不是同一个**（哪怕看起来参数一样，只要不是同一份引用也可能拆）
- Shader Keyword/变体不同（例如有的开法线贴图、有的不开）
- 使用不同纹理（除非用 Texture2DArray/Bindless 等高级方式）
- 不同 Lightmap、不同探针/反射探针设置常导致拆批
- 渲染队列不同（Opaque/Transparent）
- 使用 `renderer.material`（会复制材质）导致每个对象材质实例不同 → 直接破 instancing

### SRP Batcher

SRP Batcher 是 URP/HDRP（Scriptable Render Pipeline）里的一个 CPU 优化机制，目标是：

> **让很多 DrawCall 即使不能合并成一个，也能“提交得更便宜”。**
>  重点优化的是 **SetPass / 绑定材质常量（CBUFFER）** 这部分 CPU 开销。

所以它的典型效果是：

- Profiler 里 **Batches 不一定下降**
- 但 **CPU Render Thread / Main Thread 的渲染开销下降**明显
- 尤其是“同一 Shader、不同材质、很多物体”这种场景

------

#### 它为什么能快：底层问题在哪

在 SRP 里，每画一个物体（一次 Draw）CPU 通常要做一堆工作：

1. 选择 Shader/Pass（可能还要处理关键字变体）
2. 绑定材质相关的常量缓冲（Material properties）
3. 绑定每个物体的常量（ObjectToWorld、Lightmap、Probe、PerObject 数据）
4. 做各种状态验证、设置 GPU pipeline state
5. 发出 draw

这些步骤里，“**材质常量的绑定/更新**”会导致很多重复工作（尤其同一个 shader、材质切来切去时）。

------

#### SRP Batcher 的核心做法（底层机制）

它把 shader 需要的常量分成两类，并用两套缓存策略：

##### 1）Per-Material 数据（材质级）

比如 BaseColor、Metallic、Smoothness、贴图强度等——**同一个材质在很多物体上都一样**。

SRP Batcher 会把这些 **按材质**打包到一个 GPU 常量缓冲布局里，并尽量做到：

- **材质数据只在需要时更新一次**
- 之后切换到该材质时，不用重复做昂贵的“重新组装/上传/绑定”流程

##### 2）Per-Object 数据（物体级）

比如 ObjectToWorld、LightProbe、Lightmap ST、每个 Renderer 的数据等——**每个物体都不同**。

这部分仍然每次 draw 需要更新，但 SRP Batcher 把它做成**统一格式的 per-draw buffer**，减少各种杂散的状态切换成本。

**结果：**即使你有 1000 个 draw，SRP Batcher 也能让“每个 draw 的 CPU 额外工作量”小很多。

> 直觉类比：
>  以前每画一个物体都要“重新整理一套工具箱”；
>  SRP Batcher 把工具箱按标准规格提前整理好（材质箱+物体箱），每次只换小盒子。

------

#### 使用前提（必须满足什么才会生效）

SRP Batcher **不是对所有 shader 都生效**。关键前提是 shader 必须“SRP Batcher Compatible”。

最核心的一条（抓住它就够了）：

> **材质属性必须放在 `CBUFFER_START(UnityPerMaterial)` 里，并且布局符合 SRP 预期。**

#### 你在 Unity 里会看到的表现

- Shader Graph：有“**SRP Batcher Compatible**”相关提示/设置（不同版本位置略有差异）
- 自定义 HLSL：要用 SRP 的规范 CBUFFER 写法（URP/HDRP 模板一般都对）

------

#### 它的作用 vs 传统“合批”的区别

##### 传统合批（Static/Dynamic/Instancing）

- **目标**：减少 DrawCall 数量
- **结果**：Batches 下降明显
- **本质**：把多个物体合成一次提交（或一次 instanced 提交）

##### SRP Batcher

- **目标**：降低每个 DrawCall 的 CPU 提交成本（尤其 SetPass/常量绑定）
- **结果**：Batches 可能差不多，但 CPU 渲染时间下降
- **本质**：不合并 draw，而是让 draw “更便宜”

------

#### 缺点与限制

1. **不兼容的 Shader 就完全吃不到收益**
    例如某些旧 shader、自己写的 shader 没按 SRP 规范组织 CBUFFER。
2. **关键字/变体爆炸仍然会贵**
    SRP Batcher 并不能消灭 shader variant 切换成本：
   - 不同 keyword（开关法线、阴影、透明模式）会导致不同 pipeline 状态
   - 仍然会产生“切换开销”和分组断裂
3. **它不直接减少 GPU 负载**
    顶点/像素还是照算；它主要省 CPU。
