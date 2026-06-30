# c++基础知识

#### 一、全局变量和局部变量

- 全局变量在main函数外声明
- 局部变量和全局变量的名称可以相同，但是在函数内，局部变量的值会覆盖全局变量的值。

#### 二、整数常量

- 0x 或 0X 表示十六进制，0 表示八进制
- 后缀U 表示无符号整数（unsigned），L 表示长整数（long）。后缀可以是大写，也可以是小写，U 和 L 的顺序任意。

#### 三、常量的定义(常量值不能被修改)

- **#define** 预处理器

```C++
#include <iostream>
using namespace std;
 
#define LENGTH 10   
#define WIDTH  5
#define NEWLINE '\n'
 
int main()
{
 
   int area;  
   
   area = LENGTH * WIDTH;
   cout << area;
   cout << NEWLINE;
   return 0;
}
```

- **const** 关键字

```C++
#include <iostream>
using namespace std;
 
int main()
{
   const int  LENGTH = 10;
   const int  WIDTH  = 5;
   const char NEWLINE = '\n';
   int area;  
   
   area = LENGTH * WIDTH;
   cout << area;
   cout << NEWLINE;
   return 0;
}
```

#### 四、存储类

- mutable成员变量，可以在const成员函数中修改

```C++
class Example {
public:
    Example() : value(0), cachedValue(0) {}

    // 常量成员函数
    int getValue() const {
        return value; // 读取常量成员
    }
    
    // 修改 mutable 成员
    void increment() {
        ++value;
        cachedValue = value * 2; // 修改 mutable 成员
    }
    
    int getCachedValue() const {
        return cachedValue; // 读取 mutable 成员
    }

private:
    int value;                 // 常规成员，不能在 const 函数中修改
    mutable int cachedValue;   // 可修改成员，可以在 const 函数中修改
};
int main() {
    const Example ex;
    // ex.increment(); // 错误：无法在 const 对象上调用非 const 函数
    // ex.value = 10;  // 错误：无法修改 const 对象的成员
    std::cout << "Value: " << ex.getValue() << std::endl;
    std::cout << "Cached Value: " << ex.getCachedValue() << std::endl; // 输出为 0
    return 0;
}
```

#### 智能指针

在c++中，栈中的数据会由系统自动管理内存，堆中则不是。new的作用是为变量或者对象请求内存（同时声明出来一个变量），会在堆中分配一个内存给该变量，此时就需要程序员来进行内存管理。

所以使用智能指针进行内存管理就十分方便

| **特性**     | **C++ 智能指针 (std::unique_ptr)**                           | **C# 的引用与 GC 机制**                                      |
| ------------ | ------------------------------------------------------------ | ------------------------------------------------------------ |
| **释放时机** | **确定性的（Deterministic）** 精准在离开大括号的**那一瞬间**立刻析构、释放内存。 | **非确定性的（Non-deterministic）** 离开大括号时只是断开连接，真正释放取决于 GC 什么时候运行。 |
| **底层开销** | **零成本抽象（Zero Cost）** 没有后台进程，全靠编译器在编译时插入释放代码。 | **有后台开销** GC 是一个后台线程，定期扫描内存，运行时会带来短暂的性能卡顿（GC Pause）。 |

# STL容器

## Vector

==注==:未指定vector容器的容量就访问其内容会造成越界报错，如下

```C++
//错误
vector<int> arr;
//没有指定arr的大小就直接访问会造成越界
arr[0]=1;

vector<int> arr(nums.size());
//正确
arr[0]=1;

//初始化大小和元素
vector<int> answer(len, 0);
```



```c++
// 声明一个存储整数的 vector
vector<int> numbers;
///访问元素
vector<int> v = {10, 20, 30, 40, 50};

v[2];            // 30 (不检查边界，最快)
v.at(2);         // 30 (检查边界，越界抛出异常)
v.front();       // 10 (第一个元素)
v.back();        // 50 (最后一个元素)
v.data();        // 返回底层数组指针

/////添加元素
vector<int> v = {1, 2, 3};

// 末尾添加
v.push_back(4);           // [1,2,3,4]
v.emplace_back(5);        // C++11, 效率更高: [1,2,3,4,5]re
// 中间插入
v.insert(v.begin() + 2, 99);  // [1,2,99,3,4,5]
v.insert(v.begin(), 3, 0);    // 插入3个0到开头

////删除元素
vector<int> v = {1, 2, 3, 4, 5, 6, 7, 8};

// 删除末尾元素
v.pop_back();             // 删除8

// 删除指定位置元素
v.erase(v.begin() + 2);   // 删除3

// 删除范围
v.erase(v.begin() + 1, v.begin() + 4); // 删除[2,3,4]

// 清空所有元素
v.clear();                // 清空vector

// 删除特定值（需要算法头文件）
#include <algorithm>
v.erase(remove(v.begin(), v.end(), 5), v.end());



//读取容器中元素的个数
numbers.size()
    
// 清空 vector
numbers.clear();


//容量查询
vector<int> v = {1, 2, 3};

v.size();         // 元素个数: 3
v.empty();        // 是否为空: false
v.capacity();     // 当前分配的空间大小 (>= size)
v.max_size();     // 理论上可存储的最大元素数

```

## unordered_set

==注==，该容器的元素值只能通过迭代器访问，可以通过以下方式获取unordered_set的头指针，然后指针++的形式获取其它元素

```c++
unordered_set<int> n = {10, 20, 30};

// 1. 获取迭代器
auto it = n.begin();  // it 指向第一个元素
//什么是迭代器：迭代器是一个类对象，里面可能封装了节点指针、桶索引、容器信息等

// 2. 解引用获取值
cout << *it << endl;  // 输出：10（或其他元素，因为unordered_set无序）

// 3. 迭代器移动到下一个元素
it++;
cout << *it << endl;  // 输出：下一个元素

// 4. 比较迭代器
auto end_it = n.end();  // end() 返回尾后迭代器
while (it != end_it) {
    cout << *it << " ";
    it++;
}

//
begin() -> 指向第一个元素
end() -> 指向最后一个元素后面的位置
只有指向真实元素的迭代器才能 *it
end() 不能解引用，因为它不对应任何元素
```



```c++
//该容器不允许重复的整数
//创建一个空的 unordered_set
unordered_set<int> uset;

//插入元素
uset.insert(10);

//查找元素
auto it = uset.find(10);
if (it != uset.end()) {
  // 元素存在
}

//删除元素
uset.erase(10);

//大小和空检查
size_t size = uset.size();
bool isEmpty = uset.empty();

//清除容器
uset.clear();

//检查指定元素是否在容器中
uset.count();
```

## unordered_map

```c++
// 默认构造
unordered_map<int, string> myMap;

// 构造并初始化
unordered_map<int, string> myMap = {{1, "one"}, {2, "two"}};

// 构造并指定初始容量
std::unordered_map<int, std::string> myMap(10);

// 构造并复制另一个 unordered_map
std::unordered_map<int, std::string> anotherMap = myMap;

//插入元素
myMap.insert({3, "three"});

//访问元素
std::string value = myMap[1]; // 获取键为1的值

//删除元素
myMap.erase(1); // 删除键为1的元素


```

### unordered_map访问键值的方式

```C++
//查找元素,如果查找到了，那么会返回指向该元素的指针
auto it = myMap.find(2); // 查找键为2的元素
if (it != myMap.end()) {
    std::cout << "Found: " << it->second << std::endl;
}
//表示键（it为指针）
it->first
//表示值
it->second
    
//在以下的情况下
unordered_map<string,vector<string>> map;
vector<vector<string>> res;
for(auto p : map) {           // p 是 pair<const string, vector<string>> 类型
    res.push_back(p.second);  // ✅ 正确：使用点操作符
}
```

## 队列queue

常用操作

- `empty()`: 检查队列是否为空。
- `size()`: 返回队列中的元素数量。
- `front()`: 返回队首元素的引用。
- `back()`: 返回队尾元素的引用。
- `push()`: 在队尾添加一个元素。
- `pop()`: 移除队首元素。
- `emplace(args...)`：**原地构造**元素并入队（避免一次拷贝/移动）

## 栈stack

- `push()`: 在栈顶添加一个元素。
- `pop()`: 移除栈顶元素。
- `top()`: 返回栈顶元素的引用，但不移除它。
- `empty()`: 检查栈是否为空。
- `size()`: 返回栈中元素的数量。

```c++
#include <iostream>
#include <stack>

int main() {
    std::stack<int> s;

    // 向栈中添加元素
    s.push(1);
    s.push(2);
    s.push(3);

    // 访问栈顶元素
    std::cout << "Top element is: " << s.top() << std::endl;

    // 移除栈顶元素
    s.pop();
    std::cout << "After popping, top element is: " << s.top() << std::endl;

    // 检查栈是否为空
    if (!s.empty()) {
        std::cout << "Stack is not empty." << std::endl;
    }

    // 打印栈的大小
    std::cout << "Size of stack: " << s.size() << std::endl;

    return 0;
}
```

# c++自带的排序算法

需要包含头文件#include <algorithm>

| 算法                                    | 功能                     | 时间复杂度 | 稳定性   |
| :-------------------------------------- | :----------------------- | :--------- | :------- |
| **std::sort**                           | 快速排序（或内省排序）   | O(n log n) | ❌ 不稳定 |
| **std::stable_sort**                    | 稳定排序（通常归并排序） | O(n log n) | ✅ 稳定   |
| **std::partial_sort**                   | 部分排序（堆排序）       | O(n log k) | ❌ 不稳定 |
| **std::nth_element**                    | 找到第n个元素并分区      | O(n)       | ❌ 不稳定 |
| **std::make_heap** + **std::sort_heap** | 堆排序                   | O(n log n) | ❌ 不稳定 |
| **std::inplace_merge**                  | 原地归并                 | O(n log n) | ✅ 稳定   |

```C++
//应用到Vector上
vector<int> nums = {5, 2, 8, 1, 9, 3};
sort(nums.begin(), nums.end());

//因为哈希表是不连续的，所以先复制到vector里
unordered_set<int> uset = {5, 2, 8, 1, 9, 3};
// 方法1: 复制到vector然后排序
vector<int> vec(uset.begin(), uset.end());
sort(vec.begin(), vec.end());


```



OPenGL
