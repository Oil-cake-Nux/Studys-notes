PlayerPrefs数据持久化

# API

## 存储相关

- PlayerPrefs是什么：
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251229193336382.png" alt="image-20251229193336382" style="zoom:50%;" />

- 存储用API：
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251229194640283.png" alt="image-20251229194640283" style="zoom:50%;" />

- 读取用的API
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251229201012699.png" alt="image-20251229201012699" style="zoom:50%;" />
  判断用的API：PlayerPrefs.Haskey("myName");

- 删除：
  <img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251229201332589.png" alt="image-20251229201332589" style="zoom:50%;" />

# 反射

如下图所示：

Father、Son分别为两个类，Son继承自Father。就可以通过typeof(Father).IsAssignableFrom(sonType)来判断sonType类型的类是否实现了Father类
<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20251229221829530.png" alt="image-20251229221829530" style="zoom:50%;" />