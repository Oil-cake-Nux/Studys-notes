# 一、类型转换基础知识

- ==快捷键：光标停在报错所在行，`alt+回车`可以快速查看解决方法==

> - 定义如下类时，f不可以使用Son类中的方法，因此需强制将f转换为Son类才行

```c#
class Father
{

}
class Son : Father
{

    public void SonMethod()
    {
    }
}

Father f = new Son();//此时f不可以使用Son类中的方法
//此时可以强制类型转化
Son s = (Son)f;
```

# 二、多线程

> - 在Main函数中的程序是主线程

```c#
//获取当前程序所运行的线程,并命名输出
Thread t=  Thread.CurrentThread;
t.Name = "MainThread";
Console.WriteLine(t.Name);
```

> - 创建子线程

```c#
private static void ChildThreadMethod()
{
    Console.WriteLine("ChildThread runing!");
}
void Main(string[] args){
	//创建一个 ThreadStart 委托实例，指向 ChildThreadMethod 方法。
	//ThreadStart是C#中的一个委托类型,专门用于表示无参数且无返回值的方法（即 void 方法）。
	ThreadStart threadStart = new ThreadStart(ChildThreadMethod);
	Thread childThread = new Thread(threadStart);
	//在Main中执行完以下一个语句后，系统会创建一个新的线程来执行ChildThreadMethod方法
	childThread.Start();
	Console.WriteLine("MainThread");
}
```

```c#
ThreadStart threadStart = new ThreadStart(ChildThreadMethod);
Thread childThread = new Thread(threadStart);
//将以上语句改为以下同意正确，因为C# 编译器会自动将 ChildThreadMethod 转换为 ThreadStart 委托。
Thread childThread = new Thread(ChildThreadMethod);
```

- 在Main方法内建立了childThread子线程，当主线程Main执行完毕时，若childThread还未执行完毕，那么程序不会停止

```c#
//强制终止childThread线程 
childThread.Abort(); 
//使当前线程休眠100ms
Thread.Sleep(100);
```

# 三、Windows窗口应用（WinForm）

> - 创建项目：选择Windows窗口应用（.NET  Framework）项目模版
> - 若想完成划线，画图等操作，需要查看Form.cs设计器属性->事件->在外观中找到`Paint`->双击Paint右侧的空格，此时会出现以下方法,其与操作在改方法内书写

```c#
private void Form1_Paint(object sender, PaintEventArgs e)
{  
}
```

```c#
//为当前窗体或控件创建一个 Graphics 对象，允许你直接在窗体或控件的表面进行绘图操作(即创建一个人)
Graphics g = this.CreateGraphics();
#region 怎么绘制线和字符串
//创建一支笔
//Pen p = new Pen(Color.Black);
////人握笔画图
//g.DrawLine(p, new Point(0, 0), new Point(100, 100));
////绘制字符串
//g.DrawString("QQloveYY", 
//    new Font("隶书",20),
//    new SolidBrush(Color.Red), 
//    new Point(100, 100));
#endregion
```

==补充-代码的折叠==：使用#region和#endregion语句。

> - Bitmap类：Bitmap类继承自image类,Bitmap类中有更加丰富的方法

```c#
//将资源中的图片Boss赋值给image和bm
Image image = Resources.Boss;
Bitmap bm = Resources.Boss;
//将bm中黑的部分变透明（剔除掉黑色部分）
bm.MakeTransparent(Color.Black);
g.DrawImage(image, 270, 150);
```



