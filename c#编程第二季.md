# 一、Debug

## 1.、try,catch语句

- > 语句作用：监测try内语句是否有异常，有的话跳转到catch语句执行。

- > 示例代码：

```c#
try
{
  a = Convert.ToInt32(Console.ReadLine());//在检测到异常后将不会执行后续语句，直接跳转到CATCH语句    
}
catch()//括号内为判定是否出现某种类型的异常，也可以不加括号
{
    Console.WriteLine("请重新输入您的账号");
}
```

# 二、类

## 一、类的定义

> - VS studio中类的创建：右击项目名称–>“添加“–>“类”，即可创建一个附属在该项目下的类（该类和Main函数同属一命名空间） 
> - 类中的数据和函数称为类中的成员
> - 定义的示例代码：

```c#
class Customer//定义了一个Customer类
    {
        public string name;
        public int age;
        public string address;
        public string createtime;
        public void Show() {
            Console.WriteLine("姓名：" + name);
            Console.WriteLine("年龄：" + age);
            Console.WriteLine("地址：" + address);
            Console.WriteLine("创建时间：" + createtime);
        }
    }
```

## 二、类的声明与实例化

> - 示例代码：

````c#
Customer c1；//声明
c1=new Customer();//实例化（构造）
Customer c1 = new Customer();//声明加实例化（构造）
````

==注==：结构体声明后不需要实例化，即可给内部变量赋值等操纵，而类声明后必须执行实例化操作。

> - 函数补充:

```c#
Math.Sqrt(x);//对x开平方
```

## 三、类中数据private、public和protected类型

> - 如下代码中，x、y、z为private型，只可以在*Vector3*类中进行访问，因此赋值与访问操作需要使用Setx、Getx操作完成
>
>   也可以在Setx方法中添加限制。
>   
> - protected也具有保护数据的功能，但protected下的成员可以被派生类访问，而private下的成员不可以。

```c#
class Vector3//定义了一个Customer类
    {
        private float x; 
		private float y; 
		private float z;
		public void Setx(float temp) { //
            if(temp<0)
                return;
   			 x = temp; 
		}//
		public void Sety(float temp)
		{
        	y = temp;
		}
		public void Setz(float temp)
		{
   		 z = temp;
		}
		public float Getx()
		{
   		 return x;
		}
    }
```

==注==：对float型变量赋小数值时，需最后边f。

## 四、类中的构造函数

> - 构造函数：在构造对象（类）时，对象的初始化是自动的，但在初始化对象的过程中有时候需要做一些额外的工作，例如需要初始化对象中的某个数据，这样就可以用到构造函数,==一个对象中构造函数可含多个==，但需参数不同。
> - 示例代码:无返回值类型,函数名要和对象名完全一致

```c#
class Customerstruct
{
    private string name;
    private int age;
    private string address;
    private string createtime;
    public Customerstruct(int arg)
    {
        age = arg;
        Console.WriteLine(age);
    }
    public Customerstruct()
    {
        Console.WriteLine(age);
    }
}
```

- 当执行Customerstruct c1=new Customerstruct （18）；后会自动调用执行第7行的构造函数。
- 构造函数也可以使用以下形式，以增加代码的可读性,==其中this.name代表类中定义的name==。

```c#
public Customerstruct(string name,int age,string adress,string createtimre)
{
    this.name = name;
    this.age = age; 
    this.address = adress;
    this.createtime = createtimre;
}
```

## 五、类中的属性（get,set)

> - 示例代码，属性的定义：示例中get、set中的数据可不相同，但都需是int型
> - 在get、set前加private可设置只读、只写

```c#
class Customerstruct
{
    private string name;
    private int age;
    private string address;
    private string createtime;
    public int Age	//无参数
    {
        get//还可以在get、set内添加各种代码，如“if”
        {
         	return age;   
        }
        set		//默认返回值为value
        {
            age=value;
        }
    }
}
```

> - 当使用属性时,执行如下代码会输出“18”

```c#
Customerstruct c1=new Customerstruct();
c1.Age=18;
Console.WriteLine(c1.Age);
```

- ==补充==：匿名类型（var）,在初始化后才确定其类型，确定后不可改变。

```c#
var a=18;
```

## 六、类的在内存中的存储方式

```c#
Customer c1 = new Customer("lqq",21,"周口市","2024");
Customer c2 = c1;//此赋值方式为引用赋值
```

> - 在执行上述代码后，c1与c2会一同引用堆中的数据，如下图所示，因此在执行c2.name=“lyy”;时c1.name也会改变

<img src="一、Debug.assets/image-20240920174948338.png" alt="image-20240920174948338" style="zoom:80%;" />



 ```c#
 c1=null;//表示C1空引用
 ```

- ==补充：类为引用类型，结构体为值类型，若是结构体执行c2 = c1，则是将c1的值付给了c2。==

## 七、结构体与类的区别

1.结构体是值类型，类是引用类型

2.结构体存在栈中，类存在堆中
3.结构体成员不能使用protected访问修饰符，而类可以

4.结构体成员变量申明不能指定初始值，而类可以

5.结构体不能申明无参的构造函数，而类可以

6.结构体申明有参构造函数后，无参构造不会被顶掉

7.结构体不能申明析构函数，而类可以
8.结构体不能被继承，而类可以
9.结构体需要在构造函数中初始化所有成员变量，而类随意

10.结构体不能被静态static修饰(不存在静态结构体)，而类可以

11.结构体不能在自己内部申明和自己一样的结构体变量，而类可以

- 结构体可以继承接口，因为接口是行为的抽象

| 特性             | **结构体（struct）**         | **类（class）**          |
| :--------------- | :--------------------------- | :----------------------- |
| **类型**         | 值类型                       | 引用类型                 |
| **存储位置**     | 栈（通常）                   | 堆                       |
| **内存分配**     | 直接存储值                   | 存储引用地址             |
| **继承**         | 不能继承，只能实现接口       | 支持单继承，可实现接口   |
| **默认构造函数** | 自动提供，不能自定义无参构造 | 可自定义无参构造         |
| **字段初始化**   | 声明时不能初始化实例字段     | 声明时可初始化           |
| **赋值操作**     | 复制整个值（深拷贝）         | 复制引用（浅拷贝）       |
| **null值**       | 不能为null（除非Nullable）   | 可为null                 |
| **性能**         | 适合小型数据，无GC压力       | 适合复杂对象，有GC开销   |
| **适用场景**     | 小型、不可变、轻量级数据     | 复杂对象、需要继承、多态 |

# 三、继承

## 一、实现继承

> - 定义：一个类派生与一个基类，派生类会拥有该基类所有的数据成员和函数成员，也可以添加新成员或改造基类中现有的函数。
> - 继承实现代码：可通过base.data来访问基类成员

```c#
class Father
{
    public int hp;
    public int speed;
    public void Move()
    {
        Console.WriteLine("父亲正在移动");
    }
}
class Son:Father
{
    public int data3;
    public void Funtion()
    {
        Console.WriteLine(base.data);
    }
}
```



## 二、隐藏方法与虚方法

### 1、隐藏方法

> - 对于隐藏方法，只需在派生类中重写基类中函数成员时加上new。

```c#
class Father
{
    protected int hp;
    protected int speed;
    public  void Move()
    {
        Console.WriteLine("父亲正在移动");
    }
}
class Son:Father
{
    public new void Move()//隐藏方法
    {
        Console.WriteLine("孩子正在移动");
    }
}
```

> - 执行下列代码时会调用基类的Move方法,执行下下列代码才会调用派生类重写的Move方法

```c#
Father ft = new Son();
ft.Move();//调用基类中的Move方法
```

```c#
Son ft = new Son();
ft.Move();//调用派生类中的Move方法
```

- 对于第一情况，我们需要执行后调用派生类中的Move方法，因此就需要用到==多态==，以下内容即为多态。
- 何为多态：让同一类型的对象执行相同行为时有不同的表现。

### 2、虚方法

> - 当派生类需要重写基类的函数成员时，需要对基类的该函数成员加上virtual,在派生类函数成员上加上override。

```c#
class Father
{
    protected int hp;
    protected int speed;
    public virtual void Move()
    {
        Console.WriteLine("父亲正在移动");
    }
}
class Son:Father
{
    public override void Move()
    {
        Console.WriteLine("孩子正在移动");
    }
    public  void SonAttack()
    {
        Console.WriteLine("孩子正在攻击");
    }
}
```

> - 可以声明一个基类的类，然后对其构造成派生类，反之不行。以下为“里氏替换原则”

```c#
Father ft = new Son();
ft.Move();//会执行派生类的Move方法
```

- 此时ft无法调用子类Son里的成员函数,以下解决了这个问题

### 3、里氏替换原则，is与as

- is:判断一个对象是否为指定类对象,返回值：为bool型值
- as将一个对象转换为指定类对象，返回值：成功返回指定类型对象，失败返回null

```c#
if(ft is Son) //ft使用Son来初始化，因此判断为真
{
    Son s=ft as Son; 
    s.SonAttack();
}
```



## 三、抽象类

> - 抽象类只能声明，不能实例化（构造），只有抽象类下才可以定义抽象方法。如下为Enemy抽象类的定义：

```c#
abstract class Enemy//抽象类中可以包含非抽象方法，但抽象方法必须在抽象类中
{
    public abstract void Attack();//抽象方法，无函数体，因此不能使用只能当做提醒
}
```

```c#
Enemy enemy;//该抽象类只能声明，不能被实例化
```

> - 当Boss类继承Enemy抽象类时，Boss类中必须补充Enemy类中的抽象方法，否则会报错

```c#
class Boss : Enemy
{
    public override void Attack()
    {
        Console.WriteLine("Boss正在攻击");
    }
}
```



## 四、派生类中的构造函数

> - 当实例化一个派生类时，会优先执行基类的构造函数，再执行类的构造函数。
> - 如下示例，定义了Driver基类和派生于Driver类的Base派生类。

```c#
class Driver
{
    private int hp;
    private int speed;

    public Driver(int hp, int speed)
    {
        this.hp = hp;
        this.speed = speed;
    }
    public Driver()
    {
        Console.WriteLine("Driver构造函数");
    }
}
class Base : Driver
{
    private int attack;
    public Base(int attack)
{
    this.attack = attack;
}
    public Base()
    {
        Console.WriteLine("Base构造函数");
    }
}
```

> - 若执行以下代码：会先执行Driver基类中的构造函数，再执行Base中的构造函数，但此时我们无法通过构造函数为Driver基类中的数据成员赋初值。

```c#
Base b= new Base();
```

> - 若将Base类中的：

```c#
public Base(int attack)
{
    this.attack = attack;
}
```

>  改为：

```c#
public Base(int attack,int hp,int speed):base(hp,speed)//基类中需含有具有两个参数的构造函数，且与该函数体无关
{
    this.attack = attack;
}
```

> 即可使用以下代码为Driver类中的“hp”、”speed“使用实例化时赋初值

```c#
Base b= new Base(100,12,11);
```

## 五、项目的引用

> - Visual Studio操作步骤：右击项目——点击“添加”——点击“引用”——选择需要引用的项目——点击确认——最后在代码里使用“using XXX”引入命名空间。这样就可以使用新引用的命名空间里的类了（前提是该类为public型）

# 四、常用的修饰符

## 一、存取修饰符

> - public：(公有的)存取不受限制
> - protected：(受保护的)只有包含该成员的类以及派生类可以存取
> - private：(私有的)只有包含该成员的类可以使用

## 二、类修饰符

> - abstract：(抽象类)抽象类与抽象方法的声明中必须包含abstract，抽象方法必须在抽象类中声明且不能有方法体，派生类若没有实现所有的抽象方法，则抽象类也必须声明为抽象类。
> - sealed：(密封类)阻止其他类从本类继承，密封类不能被继承，密封类中不能包含虚方法和抽象方法，密封类没有为派生类提供实现其虚方法和抽象方法的机会。

## 三、成员修饰类

> - abstract:抽象方法，没有实现。
> - sealed：密封方法，防止派生类对该方法的重载，密封方法必须对基类的虚方法进行重载，提供具体的实现方法。
> - delegate：委托
> - const：指定该类成员为常量，其值只允许读取，不允许修改。
> - event：声明一个事件
> - extern：指示方法在外部实现
> - virtual:虚拟成员
> - override：重写，对基类继承成员的新实现
> - readonly:指示一个域只能在声明时以及相同类的内部被赋值
> - static：指示一个成员属于类本身，即定义后可不实例化，==所有该类型的类共享该成员==。
> - new：在派生类中隐藏指定的基类成员，从而实现重写的功能。

## 四、static修饰符

> - 定义如下Test类，可以通过“Test.count=xx”;来给static型count来赋值。

```c#
    class Test
    {
        public int hp;
       	public static int count;
        public static void Move(){
            console.WriteLine(Move)；
            console.WriteLine("正在移动")；
        }
    }

```

> 可以通过“Test.count=xx”;来给static型count来赋值。

```c#
Test.count=xx//可以
Test.Move;//可以

Test t1=new Test();
t1.count=xx;//不可以
```

注：==静态函数只能访问静态数据成员，静态类只能包含静态成员==

# 五、接口

## 一、类继承接口

> - 一般情况下，接口不包含数据成员，接口只包含方法和属性，索引器和事件的声明。且不包含任何成员的实现方式，且类可以继承多个接口。
> - 如下列所示定义一个Ifly接口，并使Brid类继承该接口，则Brid中必须实现Ifly接口中未实现的所有方法。

```c#
	interface Ifly
    {
        void Fly();
        void Flyattack();
    }
	class Brid : Ifly,xxx    //表示类可以继承多个接口
    {
        public void Fly()
        {
            Console.WriteLine("小鸟在飞翔");
        }

        public void Flyattack()
        {
            Console.WriteLine("小鸟在攻击");
        }
    }
	class Plane : Ifly
    {
        public void Fly()
        {
            Console.WriteLine("飞机在飞翔");
        }

        public void Flyattack()
        {
            Console.WriteLine("飞机在攻击");
        }
    }
```

> - 对于Ifly接口、Brid类，以下语句都是可以的

```c#
//使用Brid类声明
Brid fly = new Brid();
fly.Fly();
fly.Flyattack();
//使用Ifly接口声明
Ifly fly = new Brid();
fly.Fly();
fly.Flyattack();
//实现多态,先实例化为Brid类，再实例化为Plane类
Ifly fly = new Brid();
fly.Fly();
fly.Flyattack();
fly=new Plane();
fly.Fly();
fly.Flyattack();
```

## 二、接口继承接口

```c#
	interface Ifly
    {
        void Fly();
    }
	interface Ifly1:Ifly
    {
        void Fly1();
    }
```

> - 若有一Brid类继承Ifly1接口，则Brid类需要补充定义Fly和Fly1两个方法。

# 六、运算符重载

## 一、重载运算符“==”

> - 创建以下类

```c#
class Driver
{
   private int hp;
   private int speed;

   public Driver(int hp, int speed)
   {
      this.hp = hp;
      this.speed = speed;
   }
}
```

> 若执行以下语句

```c#
//以下语句会输出False，因为比较的是d1和d2的引用(内存地址)
Driver d1=new Driver(20,10);
Driver d2=new Driver(20,10);
console.WriteLine(d1==d2);

//以下语句会输出True，因为此时d1和d2的引用相同   
Driver d1=new Driver(20,10);
DRiver d2=d1；
console.WriteLine(d1==d2);
```

> - 因此我们要重载运算符“==”，使其可以对不用引用的类进行判断是否相等。以下是重载代码。

```c#
internal class Student
{
    private int age;
    private string name;
    private long id;

    public Student(int age, string name, long id)
    {
        this.age = age;
        this.name = name;
        this.id = id;
    }
    //必须对“==”和“！=”同时重载
    public static bool operator==(Student s1, Student s2)
    {
        if(s1.age==s2.age&&s1.name==s2.name&&s1.id==s2.id) 
            return true;
        return false;
    }
    public static bool operator!=(Student s1, Student s2)
    {
        bool result = s1== s2;
        return !result;
    }
}
```

```c#
//此时再执行以下语句时会输出True
Driver d1=new Driver(20,10);
Driver d2=new Driver(20,10);
console.WriteLine(d1==d2);
```

# 七、列表dsad

## 一、列表的基本方法

> - 列表与数组十分相似，只不过其提供了更加方便的运算方法。
> - 列表的常用操作代码：

```c#
List<int> list = new List<int>();//声明列表

List<int> list = new List<int>(30，,212,3201);//声明列表并赋初值

list.Add(702);//往list里添加数据

list[1]=32;//修改列表里的值

Console.WriteLine(list[3]);//输出列表中第四个数据

list.Capacity = 100;//获取和设置列表的容量

list.Count;//获取列表中元素的数量 

list.Insert(3,100);//在列表的第四个位置插入元素100

list.Remove(100);//删除掉匹配到的第一个数据

list.RemoveAt(2);//删除索引为二的数据

list.IndexOf(30);//查找列表中第一个30数据，并返回其索引值

list.Sort;//对列表从小到大排序
```

## 二、列表的内部数据

> - 1,列表内部数据是使⽤数组进⾏的存储，⼀个空的列表内部会有⼀个⻓度为0的数组，当
>   给列表中添加元素的时候，列表的容量会扩⼤为4，如果添加第5个的时候，列表的⼤⼩
>   会重新设置为8，如果添加第9个元素，列表容量会扩⼤为16，依次增加。当列表的中的
>   容量发⽣改变的时候，它会创建⼀个新的数组，使⽤Array.Copy()⽅法将旧数组中的元素
>   复制到新数组中。为了节省时间，如果事先知道要存储的数据的个数，就可以利⽤列表的
>   构造函数指定列表的容量⼤⼩，⽐如下⾯的
>   
>   List<int> intlist = new List<int>(10);创建了⼀个初始容量为10的列表，当容量不够⽤的时
>   候，每次都会按照原来容量的2倍进⾏扩容。

# 八、泛型

## 一、泛型类

> - 泛型：通过参数化类型来实现在同⼀份代码上操作多种数据类型。利⽤“参数化类型”将类型抽象
>   化，从⽽实现灵活的复⽤。以下为示例代码

```c#
class Add<T>//本例中T为任意可以相加的参数类型
{
    private T x;
    private T y;
    public Add(T x, T y)
    {
        this.x = x;
        this.y = y;
    }
    public T add(T x, T y)
    {
        dynamic num1 = x;//动态类型
        dynamic num2 = y;
        dynamic result = num1+num2;
        return (T)result;
    }
}


Add<int> shu = new Add<int>(3,5);//该泛型的声明与实例化，此时T即为int型。
```

## 二、类中的ToString方法

> - 每个类中都默认有ToString方法，如下列Program类。

```c#
//声明实例化Program类
Program p=new Program();
//输出调用ToString方法,此时会输出p的路径，以下俩个语句是完全相同的
Console.WriteLine(p.ToString());
Console.WriteLine(p);
```

> - 重写ToString方法,可以在执行Console.WriteLine(s);后输出我们想要输出Student结构体内的变量

```c#
internal class Student
{
    private int age;
    private string name;

    public Student(int age, string name)
    {
        this.age = age;
        this.name = name;
    }
    //使用override重写ToString方法
    public override string ToString()
    {
         string result=name+":"+age;
        return result;
    }
}
//此时执行下列代码后会输出"18:lqq"
Student s=new Student(18,"lqq");
Console.WriteLine(s);
```

> - 可以通过：右击鼠标——快速操作和重构——生成重写，来快速生成重写ToString方法

## 三、泛型方法

> - 定义如下泛型方法并输出:

```c#
public static T a<T>(T x, T y)
{
    dynamic num1 = x;//动态类型
    dynamic num2 = y;
    dynamic result = num1 + num2;
    return (T)result;
}


Console.WriteLine(a<int>(10, 29));
```

## 四、使用泛型类构建MyList列表

> - 构建如下列表，其功能注释表示

```c#
internal class MyList<T>
{
    private T[] data=new T[0];
    private int count=0;//表示列表内数据个数
    //定义属性，用来返回列表容量
    public int Value
    {
        get
        {
            return data.Length;
        }
    }
    //定义Add方法用来添加数据
    public void Add(T item)
    {
        if (data.Length == 0)
        {
            data = new T[4];
        }
        if (count == data.Length)
        {
            T[] temp=new T[2*count];
            for (int i=0; i<count; i++)
            {
                temp[i]=data[i];
            }
            data = temp;
        }
        data[count] = item;
        count++;
    }
```

## 五、索引器

> - 在以上类中添加索引器

```c#
public T this[int index]
{
    get
    {
        //如果索引越界，则抛出异常
        if (index < 0 || index > count - 1)
        {
            throw new System.ArgumentOutOfRangeException();
        }
        return data[index];
    }
    set
    {
        if (index < 0 || index > count - 1)
        {
            throw new ArgumentOutOfRangeException("索引参数超出范围了");
        }
        data[index] = value;
    }
}
```

==注：当类中有私有数组时，使用索引器可以更加方便的访问该数组内数据。==

> - 当通过索引器访问数组内数据时需执行以下代码：

```c#
 MyList<int> list = new MyList<int>();
list.Add(1);
list.Add(1);
list.Add(1);
list.Add(1);
list.Add(199);
Console.WriteLine(list[4]);//会输出199
```

> - 补充：Equals用来比较两个元素是否相同，当元素类型不能用==比较时通常用它，如下示例代码

```c#
item.Equals(data[i])//比较item和data[i]的值，相同返回True
```

# 九、万物之父（object类型)

## 1、object的常见用法

- object类型的变量可以实例化为任何类型的变量

```;
//值类型的object
object o1 = 1f;	
float f1 = (float)o1;

//引用类型的object
object o2 = new Monster();
if(o2 is Boss)
{
    (o2 as Boss).Skill();
}

//string类型
object str = "12344"
string str2 = str as string;
string str2 = (string)str;

//数组类型
object o3 = new int[10];
int[] arr=(int[])o3;
int[] arr1=o3 as int[];
```

## 2、装箱与拆箱

- 装箱：用object存值类型
- 拆箱：再把object转为值类型

```c#
//值类型的object
object o1 = 1f;	//装箱
float f1 = (float)o1; //拆箱
```

# 10、string

- 常使用的方法

```c#
```

# 11、委托

## 什么是委托：

 相当于一组方法的列表的引用

> **C# 中的一种引用类型**，用于**定义方法的签名（即方法的参数列表和返回值类型）**，并可以存储对**符合该签名的方法的引用**。通过委托可以实现对方法的**间接调用**，同时支持 “多播”（即绑定多个方法，调用委托时会依次执行所有绑定的方法），是实现事件、回调逻辑的核心机制之一。
>
> 简单说就是定义一个函数模板，返回值和参数类型与该委托模板相同的函数可以绑定到该委托上，一个委托可以绑定多个函数，调用时会顺序执行该委托

```c#
// 定义委托：规则是“接收string类型的快递单号，返回bool类型的结果”
public delegate bool ExpressDelegate(string expressNo);

// 小明的代收逻辑（符合ExpressDelegate的规则）
public static bool XiaoMingReceive(string expressNo)
{
    Console.WriteLine($"小明代收了快递，单号：{expressNo}");
    return true; // 返回“已收到”
}

// 小红的代收逻辑（也符合规则）
public static bool XiaoHongReceive(string expressNo)
{
    Console.WriteLine($"小红代收了快递，单号：{expressNo}");
    return true;
}

// 创建委托实例，先绑定小明
ExpressDelegate expressTask = XiaoMingReceive;
// 再绑定小红（多播：委托里现在有2个函数）
expressTask += XiaoHongReceive;
// 调用委托，传入快递单号

bool result = expressTask("SF123456789");
// （可选）空检查：避免委托没绑定函数时调用报错
// expressTask?.Invoke("SF123456789");

// 不想让小红代收了，从委托中移除她
expressTask -= XiaoHongReceive;
```

注：事件于委托的区别，事件的本质是**对委托实例的安全封装与访问限制**，仅对外暴露「订阅（`+=`）」和「取消订阅（`-=`）」操作，避免外部代码随意修改委托、触发委托执行，实现更安全的发布 - 订阅模式，如下列所示。

==实例==：**实例（instance）**就是：**按照某个“类型/类”的定义，在内存里创建出来的一个具体对象**

## 委托的底层逻辑

**委托（delegate）在语义上就是“指向方法的引用”**，但它不是 C/C++ 那种“裸函数指针”。在 CLR/.NET 里，委托是一个**类型安全的对象**

可以把一个普通（单播）委托理解成下面这几样信息的组合：

- **Target**：目标对象引用（实例方法才有；静态方法通常为 null）
- **Method**：要调用的方法（内部是运行时方法句柄/入口信息，而不是你能直接操作的指针）

也就是要让delegate知道是那个实例中的那个方法。

### 多播委托

1）多播委托可以看成**保存了一个“调用列表（invocation list）”**：里面按顺序存放多个“单播委托条目”。

2）当+= / -=处理委托时，实际上就是重新创建了一个多播委托，
因为==委托（包括多播委托）是**不可变（immutable）**语义==：

- `a += b` 本质是 `a = Delegate.Combine(a,b)`
- Combine 会创建**一个新的多播委托对象**（或新的 invocation list）

```c#
// 委托 - 公共访问
public delegate void MyDelegate();
//定义一个委托
public MyDelegate myDelegate;

// 外部代码可以：
myDelegate = SomeMethod;  // 重新赋值（会覆盖之前的）
myDelegate();            // 直接调用
myDelegate = null;       // 清空所有订阅

// 事件 - 受控访问
public event MyDelegate MyEvent;

// 外部代码只能：
MyEvent += SomeMethod;   // 订阅
MyEvent -= SomeMethod;   // 取消订阅
// MyEvent = SomeMethod; // ❌ 编译错误！不能重新赋值
// MyEvent();            // ❌ 编译错误！不能直接调用
```



# 十二、Reflection反射

实现原理：可以在加载程序运行时,动态获取和加载程序集,并且可以获取到程序集的信息反射即在运行期动态获取类、对象、方法、对象数据等的一种重要手段

```c#
using System.Reflection; // 反射的核心命名空间

// 1. 获取当前程序集（两种常用方式）
Assembly currentAssembly = Assembly.GetExecutingAssembly(); // 获取当前代码所在的程序集
// 或 Assembly currentAssembly = Assembly.GetCallingAssembly(); // 获取调用当前方法的程序集

// 2. 从程序集中获取目标类的Type（需传入「命名空间.类名」，否则可能找不到）
Type targetClassType = currentAssembly.GetType("YourNamespace.TargetClass");

// 示例：假设当前项目有类「GameLogic.Player」
Type playerType = Assembly.GetExecutingAssembly().GetType("GameLogic.Player");
```

- “类（类型）本身” 和 “Type 对象” 的本质区别:

  > 类是**编译后的代码实体**（是程序运行的 “模板”），而`Type`是**该类的 “元数据描述对象”**（是程序运 行时用来 “了解这个类是什么样的” 工具）—— 两者是 “被描述者” 和 “描述者” 的关系，`Type`的核心价值是**支持 “运行时动态操作类的元数据”**，这是 “直接用类本身” 做不到的。

# **自定义特性（Custom Attribute）**（也称为注解）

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
  

# 内存相关

## 托管堆与非托管堆

| 概念         | 比喻               | 管理方式                                   |
| :----------- | :----------------- | :----------------------------------------- |
| **托管堆**   | 酒店的自动入住系统 | **自动管理**：系统自动分配房间、清理房间   |
| **非托管堆** | 自己租的房子       | **手动管理**：自己签约、自己打扫、自己退租 |

### 托管堆

**特点：**

- **自动管理**：由CLR（公共语言运行时）的GC（垃圾回收器）管理

- **引用类型**：存储class对象、数组、字符串等
- **GC开销**：分配和回收有性能开销
- **内存碎片**：可能产生内存碎片

### 非托管堆

**特点**：

- **手动管理**：需要显式分配和释放
- **无GC**：不触发C#垃圾回收
- **性能高**：分配速度快，无自动管理开销
- **风险高**：可能内存泄漏

### 相关机制

1. **托管堆分配**：
   - 每次使用`Instantiate`创建GameObject时，Unity会在内存中分配空间。虽然GameObject本身是Unity引擎对象（位于非托管堆），但与之关联的组件（如MonoBehaviour脚本）以及这些组件中使用的托管类型（如数组、列表、字符串等）会在托管堆上分配内存。
   - 同样，当调用`Destroy`时，Unity会标记对象为销毁，但实际的内存回收并不是立即发生的。特别是，托管堆上的内存需要等待垃圾回收器（Garbage Collector）运行才能回收。
2. **垃圾回收触发**：
   - 当频繁地实例化和销毁对象时，托管堆上会产生大量内存分配。托管堆上的内存分配和释放并不是同步的，垃圾回收器会定期运行以回收不再使用的内存。
   - 每次垃圾回收器运行时，它会暂停所有托管代码的执行（即所谓的“GC停顿”），直到回收完成。这会导致游戏卡顿，影响性能。
3. **Unity的销毁机制**：
   - 调用`Destroy`并不会立即释放内存。Unity会在适当的时机（通常是在渲染帧之间）执行实际销毁。对于GameObject，销毁操作包括从场景中移除、调用OnDestroy方法等。
   - 即使GameObject被销毁，它之前占用的托管堆内存也不会立即释放，直到垃圾回收器运行。

