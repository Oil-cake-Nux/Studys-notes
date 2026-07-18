# 技巧总结

1、可以使用unordered_set存vector，这样能够去重vector中的元素，也能快速查看是否存在某元素。

2、可以使用vector<int> sarray(26);来记录字符串，可以很方便的进行不同字符串中字符是否相同的判断

# 哈希

## 1、第一题两数之和：

知识点：

> 1. 使用带键值的哈希表unordered_map<int,int>来记录查询过的元素和对应元素的索引号，可以非常方便的查询。
> 2.  vector<int>为动态改变的数组。

```c++
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        //key存nums中的值，value存nums中对应的index
        unordered_map<int,int> pos;

        for(int i=0;i<(int)nums.size();++i)
        {
            int need = target-nums[i];
            //没找到就返回pos.end();找到了就返回哈希表的那一项的引用
            auto at = pos.find(need);

            if(at!=pos.end()){
                //{it->second, i}用来构造一个 vector<int>
                return {at->second,i};
            }
            pos[nums[i]] = i;
        }
        return {};
    }
};
```

## 2、字母异位词分组

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260108211330310.png" alt="image-20260108211330310"  />

```C++
//解法一：使用哈希映射map存储string和与其相同字母的组合，重点在于如何将这些字母相同的词装进同一键值中
//所以就使用array数组来存储字母出现的次数，因为该数组的索引值为词的字母本身，所以如果一个词的所有字母相同，那么该字符串肯定相同。然后再将字符串的索引值和值同时装入string key，这就使相同字母的不同词有了相同的key，然后再使用该key装进map中。
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        //使用哈希映射存储string和其对应的组合
        unordered_map<string,vector<string>> map;
        for(string str:strs)
        {
            int array[26]={};
            //使用array数组来存储字母出现的次数
            for(char c:str)
            {
                array[c-'a']++;
            }
            string key="";
            for(int i=0;i<26;i++)
            {
                //字母异位词的array数组一定一模一样，所以该怎么将其转化为键值，使字母异位词装进同一键值的map内呢
                //就使用key字符串
                if(array[i]!=0)
                {
                    key.push_back(i+'a');
                    key.push_back(array[i]);
                }
            }
            map[key].push_back(str);
        }
        vector<vector<string>> res;
        for(auto p:map){
            res.push_back(p.second);
        }
        return res;
    }
};

//解法2；排序，然后使相同字母的词得到相同的key，思路与上边的基本相同
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> mp;
        for (string& str: strs) {
            string key = str;
            sort(key.begin(), key.end());
            mp[key].emplace_back(str);
        }
        vector<vector<string>> ans;
        for (auto it = mp.begin(); it != mp.end(); ++it) {
            ans.emplace_back(it->second);
        }
        return ans;
    }
};
```

## 3、最长连续序列

![image-20260108223904508](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260108223904508.png)

解题思路：

> 简单来说就是每个数都判断一次这个数是不是连续序列的开头那个数。
>
> 怎么判断呢，就是用哈希表查找这个数前面一个数是否存在，即num-1在序列中是否存在。存在那这个数肯定不是开头，直接跳过。
> 因此只需要对每个开头的数进行循环，直到这个序列不再连续，因此复杂度是O(n)。
> 以题解中的序列举例:
> [100，4，200，1，3，4，2]
> 去重后的哈希序列为：
> [100，4，200，1，3，2]
> 按照上面逻辑进行判断：
> 元素100是开头,因为没有99，且以100开头的序列长度为1
> 元素4不是开头，因为有3存在，过，
> 元素200是开头，因为没有199，且以200开头的序列长度为1
> 元素1是开头，因为没有0，且以1开头的序列长度为4，因为依次累加，2，3，4都存在。
> 元素3不是开头，因为2存在，过，
> 元素2不是开头，因为1存在，过。
> 完

```C++
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_set<int> numhash(nums.begin(),nums.end());
        int MaxL=0;
        //重要的一点，一定要遍历numhash，因为numhash为去重后的集合，不然会超时
        for(int n:numhash)
        {
            //检测n-1这个数是否存在，存在的话说明该数不是连续的头
            if(!numhash.count(n-1))
            {
                int num=n;
                int currentL = 1;
                while(numhash.count(num+1))
                {
                        currentL+=1;
                        num++;
                }
                MaxL=max(currentL,MaxL);
            }
        }
        return MaxL;
    }
};
```

# 双指针

## 1、移动0：

解题思路，遍历时记录目前位置0的数量，然后使元素前移0的数量个单位，最后再同一将倒数的0数量个单位至0；

![image-20260104223805479](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260104223805479.png)

```c++
class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        int num = 0;
        for(int i=0;i<nums.size();++i){
            //往前移num个
            nums[i-num]=nums[i];
            if(nums[i]==0)
                num++;
        }
        for(int i=nums.size()-1;i>nums.size()-num-1;i--)
        {
            nums[i]=0;
        }
    }
};
```

## 2、盛水最多的容器

![image-20260109161904197](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260109161904197.png)

```C++
//解题思路：使用双指针，一个头一个尾，使用maxarea记录遍历过程中的最大区域，那个指针指向值小，那个指针往中心靠。
//因为容量受到短的条影响，所以只有移动短的那一条才可能出现比现在容量大的情况
class Solution {
public:
    int maxArea(vector<int>& height) {
        //双指针遍历
        int l=0,e=height.size()-1;
        int maxarea=0;
        while(l!=e)
        {
            //得到容器的高
            int h=min(height[l],height[e]);
            int area = h*(e-l);
            maxarea=max(maxarea,area);
            if(height[l]>height[e])
            {
                e--;
            }else
                l++;
        }
        return maxarea;
    }
};
```

## 3、三数之和

属于三层for循环的优化问题

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260109173838297.png" alt="image-20260109173838297" style="zoom: 80%;" />

```C++
//解题思路：先排序，然后使用三个指针a、b、c，第一个指针在最外层for循环里稳定的从头开始往后遍历，并且如果本指针的值与上一个的相同，那就跳过此次循环，确保外循环每次的元素值都不同。第二个for循环的索引初始值为b=a+1，c=nums.size()-1；在第二个循环里面加一个while循环判断如果三值和大于0那就使c--；这样就能最快的遍历完全部的可能选择
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        //没有什么技巧，就是稍微优化的全部遍历
        vector<vector<int>> end;
        sort(nums.begin(),nums.end());
        for(int a=0;a<nums.size();a++)
        {
            if(a>0&&nums[a]==nums[a-1])
                continue;
            int b=a+1;
            int c=nums.size()-1;

            for(b;b<nums.size();b++)
            {
                if(b>a+1&&nums[b]==nums[b-1])
                    continue;
                
                while(b<c&&nums[a]+nums[b]+nums[c]>0)
                {
                    --c;
                }
                if(b==c)
                    break;
                if(nums[a]+nums[b]+nums[c]==0)
                {
                    end.push_back({nums[a],nums[b],nums[c]});
                }
            }
        }
        return end;
    }
};
```

# 滑动窗口

## 1、无重复字符的最长字串

![image-20260109194243078](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260109194243078.png)

```C++
//解题思路：使用滑动窗口，j、i索引分别表示窗口内的第一个元素索引和最后一个+1的元素索引，使用unordered_set装窗口内的元素，如果没重复的，那么i就后移，直到出现重复元素，先更新当前最大记录值，然后删除unordered_set内j索引下的值，直到无重复值。
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        unordered_set<int> nes;
        int i=0,maxl=0;
        if(s=="")
            return 0;
        for(int j=0;j<s.size();j++)
        {
            while(i<s.size()&&!nes.count(s[i]))
            {
                nes.insert(s[i]);
                i++;
            }
            maxl=max(maxl,i-j);
            nes.erase(s[j]);
        }
        return maxl;
    }
};
```



## 2、找到字符串中所有字母异位词

![image-20260109210114197](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260109210114197.png)

```C++
//解题思路：依旧使用vector<int> sarray(26);来记录字符串，使用sarray作为滑动窗口，然后使用i遍历s字符串，使用s[i]-'a'作为索引来更新窗口。
class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        int pl=p.size();
        int sl=s.size();

        vector<int> end;
        vector<int> sarray(26);
        vector<int> parray(26);
        if(pl>sl)
            return vector<int> ();
        //初始化两数组
        for(int i=0;i<pl;i++)
        {
            ++parray[p[i]-'a'];
            ++sarray[s[i]-'a'];
        }
        if(sarray==parray)
                end.push_back(0);
        for(int i=0;i<sl-pl;i++)
        {
            //这段是绝妙关键
            --sarray[s[i]-'a'];
            ++sarray[s[i+pl]-'a'];
            if(sarray==parray)
                end.push_back(i+1);
        }
        return end;
    }
    
};
```

# 普通数组

## 1、最大子数组和

![image-20260109215031471](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260109215031471.png)

```C++
class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int pre = 0, maxAns = nums[0];
        for (const auto &x: nums) {
            //如果pre为负数，那么x肯定大于pre + x
            pre = max(pre + x, x);
            maxAns = max(maxAns, pre);
        }
        return maxAns;
    }
};
```

## 2、合并区间

![image-20260111162408870](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260111162408870.png)

解法：先将数组intervals按照区间的左端点进行升序排序，然后使用start和end来表示上一个区间的左右端点。排序后的intervals数组各区间的左端点一定是升序的，所以只用考虑上一个区间的右端点是否大于此区间的左端点并且小于此区间的右端点，这样就可以使用end来灵活的合并区间，并纳入ans。

==注意==：此方法一定需要手动将最后一个区间装入ans

```C++
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        sort(intervals.begin(),intervals.end());
        vector<vector<int>> ans;
        //使用start和end来表示上一个区间的左右端点
        int start=intervals[0][0],end=intervals[0][1];
        for(int i=1;i<intervals.size();i++)
        {
            //如果第i个元素的左端点比上一个的右端点还大，那么一定不能合并
            if(intervals[i][0]>end)
            {
                ans.push_back({start,end});
                start=intervals[i][0];
                end = intervals[i][1];
            }else
            {
                if(intervals[i][1]>end)
                    end=intervals[i][1];
            }
        }
        //还需要手动再把最后一个区间装入
        ans.push_back({start,end});
        return ans;
    }
};
```

## 3、轮转数组

![image-20260111171540833](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260111171540833.png)

解法：切记一定要先对k取余

![image-20260111171607365](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260111171607365.png)

```C++
class Solution {
public:
    void rotate(vector<int>& nums, int k) {
        //需要对k取余
        k=k%nums.size();
        change(nums,0,nums.size()-1);
        change(nums,0,k-1);
        change(nums,k,nums.size()-1);
        
    }
    void change(vector<int>& n,int start,int end)
    {
        while(start<end)
        {
            swap(n[start],n[end]);
            start++;
            end--;
        }
    }
};
```

## 4、除了自身以外数组的乘积

![image-20260111180022165](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260111180022165.png)

解法：//先顺序遍历一遍nums得到i元素左侧元素的乘积，然后逆序遍历边计算i右侧元素乘积，边计算最终结果

```C++
class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        //先顺序遍历一遍nums得到i元素左侧元素的乘积，然后逆序遍历边计算i右侧元素乘积，边计算最终结果
        //
        vector<int> arr(nums.size());
        //因为第0个元素左边没有其它元素，所以为1
        //没有指定arr的大小就直接访问会造成越界
        arr[0]=1;
        for(int i=1;i<nums.size();i++)
        {
            arr[i]=arr[i-1]*nums[i-1];
        }
        int r=1;
        for(int i=nums.size()-1;i>=0;i--)
        {
            arr[i] = arr[i]*r;
            //计算下一个元素的右边所有元素的乘积
            r*=nums[i];
        }
        return arr;
    }
};
```

# 矩阵

## 1、矩阵置零

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260111200202814.png" alt="image-20260111200202814" style="zoom:80%;" />

解题思路：第一遍循环遍历找出需要置零的行列号，然后第二遍遍历依据行列号来判断是否需要置零

```C++
class Solution {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        int r = matrix.size(),l = matrix[0].size();

        //使用两个数组表示该行或该列是否应该为0
        vector<int> row(r),list(l);
        for(int i=0;i<r;i++)
        {
            for(int j=0;j<l;j++)
            {
                if(matrix[i][j]==0)
                {
                    row[i] = list[j] = 1;
                }
            }
        }
        for(int i=0;i<r;i++)
        {
            for(int j=0;j<l;j++)
            {
                if(row[i]==1 || list[j]==1)
                {
                    matrix[i][j] = 0;
                }
            }
        }
    }
};
```

## 2、螺旋矩阵

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260111210954908.png" alt="image-20260111210954908" style="zoom:80%;" />

解法：以回字行从外到内绕圈遍历边缘的元素，每圈的左上角元素为索引为（top，left），右下角元素索引为（bottom，right）。

每层元素遍历玩后 top++;left++;bottom--;right--;向内缩圈。

难点：精确把控每一圈的索引范围。

![image-20260111211046486](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260111211046486.png)

```C++
class Solution {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        int h=matrix.size();
        int l=matrix[0].size();
        vector<int> ans;
        int left=0,top=0,right=l-1,bottom=h-1;
        //以回字的形式从外圈王内圈遍历
        while(top<=bottom&&left<=right)
        {
            //
            for(int x=left;x<=right;x++)
            {
                ans.push_back(matrix[top][x]);
            }
            for(int y=top+1;y<=bottom;y++)
            {
                ans.push_back(matrix[y][right]);
            }
            if(top<bottom&&left<right)
            {
                //遍历回字最底层
                for(int z=right-1;z>=left;z--)
                {
                    ans.push_back(matrix[bottom][z]);
                }
                //遍历回字最左侧
                for(int w=bottom-1;w>top;w--)
                {
                    ans.push_back(matrix[w][left]);
                }
            }
            top++;
            left++;
            bottom--;
            right--;
        }
        return ans;
    }
};
```

## 3、旋转图像

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260111215038489.png" alt="image-20260111215038489" style="zoom:80%;" />

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260112105254251.png" alt="image-20260112105254251" style="zoom:80%;" />

```C++
//解法1：先水平翻转整个图像，再沿对角线翻转图像，表现最优最容易理解
class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {
        int n = matrix.size();
        // 水平翻转
        for (int i = 0; i < n / 2; ++i) {
            for (int j = 0; j < n; ++j) {
                swap(matrix[i][j], matrix[n - i - 1][j]);
            }
        }
        // 主对角线翻转
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < i; ++j) {
                swap(matrix[i][j], matrix[j][i]);
            }
        }
    }
};

//解法2：每次内层循环移动需要移动的四个元素。
class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {
        int n=matrix.size();
        for(int i=0;i<n/2;i++)
        {
            //每次内层循环移动四个元素
            for(int j=0;j<(n+1)/2;j++)
            {
                int temp=matrix[i][j];
                matrix[i][j]=matrix[n-j-1][i];
                matrix[n-j-1][i]=matrix[n-i-1][n-j-1];
                matrix[n-i-1][n-j-1]=matrix[j][n-i-1];
                matrix[j][n-i-1]=temp;
            }
        }
    }
};
```

## 4、搜索二维矩阵

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260112105553170.png" alt="image-20260112105553170" style="zoom:80%;" />

解法：从右上角开始遍历，如果target大于当前值那就往下走，小于当前值就往左走，这样很快就能找到target。

```C++
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        if (matrix.empty() || matrix[0].empty()) return false;
        
        int m = matrix.size();
        int n = matrix[0].size();
        
        // 从右上角开始
        int row = 0;
        int col = n - 1;
        
        while (row < m && col >= 0) {
            if (matrix[row][col] == target) {
                return true;
            } else if (matrix[row][col] > target) {
                // 当前值太大，向左移动
                col--;
            } else {
                // 当前值太小，向下移动
                row++;
            }
        }
        
        return false;
    }
};
```



# 链表

## 1、反转链表

![image-20260105212059956](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260105212059956.png)

使用三个指针，将当前节点的next指向前一个节点，然后后移

```c++
class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        ListNode* prev = nullptr;
        ListNode* curr = head;
        while (curr) {
            ListNode* next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }
        return prev;
    }
};
```

## 2、回文链表

![image-20260105222056809](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260105222056809.png)

遍历一遍将所有元素存入vector中,然后双向遍历数组，判断是否相同

```c++
class Solution {
public:
    bool isPalindrome(ListNode* head) {
        vector<int> vals;
        while (head != nullptr) {
            vals.push_back(head->val);
            head = head->next;
        }
        for (int i = 0, j = (int)vals.size() - 1; i < j; ++i, --j) {
            if (vals[i] != vals[j]) {
                return false;
            }
        }
        return true;
    }
};
```

## 3、环形链表

### 判断是否有循环链表1

要求是有环就返回true，没有就返回false。

![image-20260105224405425](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260105224405425.png)

```c++
//第一种解法使用哈希表存储节点，循环判断节点是否存在
class Solution {
public:
    bool hasCycle(ListNode *head) {
        unordered_set<ListNode *> ListNodeArray;
        ListNode * a=head;
        while(1)
        {
            if(a==nullptr)
                return false;
                
            auto it=ListNodeArray.find(a);
            if(it!=ListNodeArray.end())
                return true;
            ListNodeArray.insert(a);
            a=a->next;
        }
    }
};

//第二种解法，使用快慢指针，如果有循环，那么一定会走到同一个节点
class Solution {
public:
    bool hasCycle(ListNode* head) {
        if (head == nullptr || head->next == nullptr) {
            return false;
        }
        ListNode* slow = head;
        ListNode* fast = head->next;
        while (slow != fast) {
            if (fast == nullptr || fast->next == nullptr) {
                return false;
            }
            slow = slow->next;
            fast = fast->next->next;
        }
        return true;
    }
};
```

### 判断是否有循环链表2

题目与以上一样没只不过要求返回环的头节点。

```c++
//解法1：依旧使用哈希表存储，返回第一个检测到重复的节点
class Solution {
public:
    ListNode *detectCycle(ListNode *head) {
        unordered_set<ListNode *> ListNodeArray;
        ListNode * a=head;
        while(1)
        {
            if(a==nullptr)
                return nullptr;
                
            auto it=ListNodeArray.find(a);
            if(it!=ListNodeArray.end())
                return a;
            ListNodeArray.insert(a);
            a=a->next;
        }
    }
};
//解法2：依旧使用快慢指针，当快慢指针相遇时从头开始走一个指针，并且让慢指针也往前走，两者一定会在环的第一个节点相遇
class Solution {
public:
    ListNode *detectCycle(ListNode *head) {
        ListNode *slow = head, *fast = head;
        while (fast != nullptr) {
            slow = slow->next;
            if (fast->next == nullptr) {
                return nullptr;
            }
            fast = fast->next->next;
            if (fast == slow) {
                ListNode *ptr = head;
                while (ptr != slow) {
                    ptr = ptr->next;
                    slow = slow->next;
                }
                return ptr;
            }
        }
        return nullptr;
    }
};
```



## 4、相交链表

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260112110008495.png" alt="image-20260112110008495" style="zoom:80%;" />

解法：AB两链表的相交处公用同一的节点，因此使用Ha、Hb分别从AB两链表同时遍历，到头了那就遍历另一个，则第一次两者相同时，一定是相交的起始节点。

```C++
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode(int x) : val(x), next(NULL) {}
 * };
 */
class Solution {
public:
    ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
        //如果任意一个为空，这返回空
        if(!headA||!headB) return nullptr;
        ListNode *Ha=headA;
        ListNode *Hb=headB;
        //Ha循环遍历链表A、链表B，Hb循环遍历链表B、链表A，最终会遍历到相交节点
        while(Ha!=Hb)
        {
            Ha=Ha==nullptr?headB:Ha->next;
            Hb=Hb==nullptr?headA:Hb->next;
        }

        return Ha;

    }
};
```



## 5、合并两个有序链表

解题思路，创建两个指针，一个指向合成的有序链表的头的前一个，一个指向已合成的有序链表的尾部，然后不断后移检查就行了；

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260106212353178.png" alt="image-20260106212353178" style="zoom: 50%;" />

```C++
class Solution {
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2)
    {
        ListNode* prehead = new ListNode(-1);
        ListNode* pre = prehead;
        if(list1==nullptr)
            return list2;
        if(list2== nullptr)
            return list1;
    

        while(list1!=nullptr&&list2!=nullptr)
        {
            if(list1->val > list2->val)
            {
                pre->next = list2;
                list2 = list2->next;
            }else
            {
                pre->next = list1;
                list1 = list1->next;
            }
            pre = pre->next;
        }
        pre->next = list1==nullptr? list2:list1;
        return prehead->next;
    }
};
```

## 6、两数相加

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260112122232022.png" alt="image-20260112122232022" style="zoom:80%;" />

解法：两个指针从前往后遍历两个链表，使用？：运算符来计算两指针指向的节点中的值，然后使用一个carry来作为进位，每次循环计算两节点的和与进位，并创建新节点来存储和，最终就能得到结果

边界条件：

1. 新建了两个链表指针表示结果链表的头尾指针，因为刚创建该链表的时候需要计算出来的和，所以在计算后再判断head是否为空，并创建节点。
2. 最后循环结束后，需要判断进位是否为0，不为0的话需要再创建一个节点来保存。

```C++
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
         ListNode *head=nullptr, *pre=nullptr;
         int carry=0;
         while(l1||l2)
         {
            int a= l1?l1->val:0;
            int b = l2?l2->val:0;
            int sum = a + b + carry;
            //判断是否有进位
            carry=sum/10;
            if(!head)
            {
                head = new ListNode(sum%10);
                pre=head;
            }
            else //否则新建节点并让pre->next指向它
            {
                ListNode* current = new ListNode(sum%10);
                pre->next=current;
                pre = pre->next;
            }
            if(l1)
                l1=l1->next;
            if(l2)
                l2=l2->next;
         }
         //计算结束后如果还有一个进位，则新建节点并指向它
         if(carry>0)
         {
            pre->next = new ListNode(carry);
         }
         return head;
    }
};
```

## 7、删除链表的倒数第N个结点

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260112150539291.png" alt="image-20260112150539291" style="zoom:80%;" />

解法：本体难就难在要考虑删除头节点时的情况

因此使用哑节点+双指针，哑节点指向头节点，即使删除了头节点，也可以使用哑节重新找回头节点。

流程就是两个指针fast、slow先指向哑节点，然后先让快指针走n+1个节点，然后再同步向前走，直到fast为nullptr，slow为要删除指针的前一个指针，然后。。。

```C++
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        //定义一个哑节点，这样就不用考虑删除头节点时的特殊情况了
        ListNode *dummy = new ListNode(0,head);
        ListNode *fast=dummy,*slow=dummy;
        for(int i=0;i<=n;i++)
        {
            fast=fast->next;
        }
        while(fast)
        {
            fast=fast->next;
            slow = slow->next;
        }
        slow->next=slow->next->next;
        ListNode *end = dummy->next;
        delete dummy;
        return end;
    }
};
```

## 8、两两交换链表中的节点

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260112191753356.png" alt="image-20260112191753356" style="zoom:80%;" />

解法：需要考虑为空或只有一个元素的情况，所以引入一个哑节点指向头结点，因为元素交换所以head‘节点回在第二位，所以输出dummyHead->next。

思路就是在保证有两个可以交换的节点的情况下进行节点交换，并使temp指向此次交换后的第二个节点。

```C++
class Solution {
public:
    ListNode* swapPairs(ListNode* head) {
        ListNode* dummyHead = new ListNode(0);
        dummyHead->next = head;
        ListNode* temp = dummyHead;
        while (temp->next != nullptr && temp->next->next != nullptr) {
            ListNode* node1 = temp->next;
            ListNode* node2 = temp->next->next;
            temp->next = node2;
            node1->next = node2->next;
            node2->next = node1;
            temp = node1;
        }
        ListNode* ans = dummyHead->next;
        delete dummyHead;
        return ans;
    }
};
```

## 9、排序列表

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260112201123500.png" alt="image-20260112201123500" style="zoom:80%;" />

解法：遍历一遍将所有的链表值遍历至数组中，然后排序，然后再将排序后的值装入链表

```C++
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* sortList(ListNode* head) {
        if(!head)
            return head;
        ListNode *ans=head;
        vector<int> value;
        while(ans)
        {
            value.push_back(ans->val);
            ans = ans->next;
        }
        sort(value.begin(),value.end());
        ans=head;
        int i=0;
        while(ans)
        {
            ans->val = value[i];
            ans=ans->next;
            i++;
        }
        return head;
    }
};
```

## 10、LR缓存

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260112211908586.png" alt="image-20260112211908586" style="zoom:80%;" />

解法：<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260112211929362.png" alt="image-20260112211929362" style="zoom:80%;" />

```C++
//自定义双向链表
struct DLinkNode
{
    int key,value;
    DLinkNode *pre;
    DLinkNode *next;
    DLinkNode():key(0),value(0),pre(nullptr),next(nullptr){}
    DLinkNode(int _key,int _val):key(_key),value(_val),pre(nullptr),next(nullptr){}
};
class LRUCache {
public:
    unordered_map<int ,DLinkNode*> cache;
    DLinkNode *head;
    DLinkNode *tail;
    int size;   //记录当前已存数据数
    int capacity;//记录缓存最大容量
    //调用时为capacity赋值
    LRUCache(int _capacity):capacity(_capacity),size(0) {
        head = new DLinkNode();
        tail = new DLinkNode();
        head->next = tail;
        tail->next = head;
    }
    
    int get(int key) {
        if(!cache.count(key))
            return -1;
        //如果存在，通过键值取出存在哈希表中的指针，然后移到最前面
        DLinkNode *node=cache[key];
        moveTohead(node);
        //输出node的value
        return node->value;
    }
    //这个点巧就巧在DLinkNode中记录着自己在哈希表中的键值，因此可以通过自生很轻松的找到自己对应在哈希表中的项，并对其执行删除操作
    void put(int key, int value) {
        if(!cache.count(key))
        {
            //如果key不存在，则新建节点并将其加入哈希表
            DLinkNode *node = new DLinkNode(key,value);
            cache[key] = node;
            addTohead(node);
            size++;
            if(size>capacity)
            {
                //删除尾节点，并删除其对应的项
                DLinkNode *node =removeTail();
                cache.erase(node->key);
            }
        }else
        {
            DLinkNode *node = cache[key];
            node->value = value;
            moveTohead(node);
        }
    }

    DLinkNode* removeTail()
    {
        //尾节点
        DLinkNode *node = tail->pre;
        removeNode(node);
        return node;
    }
    void moveTohead(DLinkNode *node)
    {
        removeNode(node);
        addTohead(node);
    }
    void removeNode(DLinkNode *node){
        node->next->pre=node->pre;
        node->pre->next=node->next;
    }
    void addTohead(DLinkNode *node)
    {
        node->pre = head;
        node->next = head->next;
        head->next->pre = node;
        head->next = node;
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */
```



# 二叉树

## 二叉树中的中序遍历

```c++
//第一种解法，递归
class Solution {
public:
    void inorder(TreeNode* root,vector<int>& num)
    {
        if(root == nullptr)
            return;
        inorder(root->left,num);
        num.push_back(root->val);
        inorder(root->right,num);
    }
    vector<int> inorderTraversal(TreeNode* root)
    {
        vector<int> num;
        inorder(root,num);
        return num;
    }
};
```

```C++
//第二种解法Morris 中序遍历
class Solution {
public:
    vector<int> inorderTraversal(TreeNode* root) {
        TreeNode* rightBest=nullptr;
        vector<int> nums;
        while(root!=nullptr)
        {
            if(root->left!=nullptr)
            {
                rightBest=root->left;
                //使用rightBest记录当前接root节点的左子树的最右侧节点
                while(rightBest->right!=nullptr&&rightBest->right!=root)
                {
                    rightBest=rightBest->right;
                }
                //如果rightBest->right还未指向当前节点，则指向
                if(rightBest->right==nullptr)
                {
                    rightBest->right=root;
                    root=root->left;
                }
                else
                {
                    nums.push_back(root->val);
                    //为什么？
                    rightBest->right = nullptr;
                    root=root->right;
                }
            }
            else
            {
                nums.push_back(root->val);
                root=root->right;
            }
        }
        return nums;
    }
};
```

## 2、二叉树最大深度

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260112212519790.png" alt="image-20260112212519790" style="zoom:80%;" />

递归，每次拿最深的那个深度值+1；

```C++
class Solution {
public:
    int maxDepth(TreeNode* root) {
        if(root==nullptr) return 0;
        return max(maxDepth(root->left),maxDepth(root->right))+1;
    }
};
```

## 3、翻转二叉树

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260112213332997.png" alt="image-20260112213332997" style="zoom:80%;" />

解法：递归调用该函数，每次都翻转先翻转左右子树，然后再将左右子树进行翻转。

```C++
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        if(root==nullptr)
            return nullptr;
        //翻转根节点下的左右子树
        TreeNode *left = invertTree(root->left);
        TreeNode *right= invertTree(root->right);
        root->left = right;
        root->right = left;
        return root;
    }
};
```

## 4、对称二叉树

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260112215044091.png" alt="image-20260112215044091" style="zoom:80%;" />

背就完了

```C++
class Solution {
public:
    bool check(TreeNode *p, TreeNode *q) {
        if (!p && !q) return true;
        if (!p || !q) return false;
        return p->val == q->val && check(p->left, q->right) && check(p->right, q->left);
    }

    bool isSymmetric(TreeNode* root) {
        return check(root->left, root->right);
    }
};
```

## 5、二叉树的直径

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260112221844097.png" alt="image-20260112221844097" style="zoom:80%;" />

解法：在求最大深度的过程中记录最大直径就可以了。

```C++
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    int ans;
    int depth(TreeNode *rt)
    {
        if(rt==nullptr)
            return 0;
        int leftD = depth(rt->left);
        int rightD = depth(rt->right);
        ans = max(ans,leftD+rightD+1);
        return max(leftD,rightD)+1;
    }
    int diameterOfBinaryTree(TreeNode* root) {
        ans=0;
        depth(root);
        return ans-1;
    }
};
```

## 6、将有序数组转化为平衡二叉搜索树

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260113134817245.png" alt="image-20260113134817245" style="zoom:80%;" />

解法：因为数组已经是升序的了，所以可以每次取数组区间的中点为本次递归新建的根节点的值，来构建出一个中序遍历为升序的平衡二叉树。

```C++
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        return helper(nums,0,nums.size()-1);
    }
    TreeNode* helper(vector<int>& nums,int start,int end)
    {
        if(start>end)
            return nullptr;
        int rt = (start+end)/2;
        TreeNode *root = new TreeNode(nums[rt]);
        root->left = helper(nums,start,rt-1);
        root->right = helper(nums,rt+1,end);
        return root;
    }
};
```

# 图

## 1、岛屿数量

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260113163753621.png" alt="image-20260113163753621" style="zoom:80%;" />

解法：//深度优先搜索正好可以遍历所有有连接的元素，所以可以遍历整个网格，通过该方式找到同一个岛屿中的全部陆地然后将其置为0，这样就相当于删除了整个岛屿，在接下来的遍历网络的过程中就不会再感知到该岛屿的存在了。

```C++
//深度优先搜索正好可以遍历所有有连接的元素，所以可以遍历整个网格，通过该方式找到同一个岛屿中的全部陆地然后将其置为0，
class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        int r=grid.size();
        if(!r) return 0;
        int c=grid[0].size();
        int num_land=0;
        for(int i=0;i<r;i++)
        {
            for(int j=0;j<c;j++)
            {
                if(grid[i][j]=='1')
                {
                    ++num_land;
                    DFS(grid,i,j);
                }
            }
        }
        return num_land;
    }
    void DFS(vector<vector<char>>& grid, int i,int j)
    {
        int r=grid.size();
        
        int c=grid[0].size();
        //先置零
        grid[i][j]='0';
        //再遍历上下左右的元素是否为一，为一的话也DFS并置零
        if(i-1>=0 &&grid[i-1][j]=='1') DFS(grid,i-1,j);
        if(i+1< r &&grid[i+1][j]=='1') DFS(grid,i+1,j);
        if(j-1>=0 &&grid[i][j-1]=='1') DFS(grid,i,j-1);
        if(j+1< c &&grid[i][j+1]=='1') DFS(grid,i,j+1);
    }
};
```

## 2、腐烂的橘子

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260113202849433.png" alt="image-20260113202849433" style="zoom:80%;" />

解法：使用广度优先搜索遍历整个网格，将腐烂橘子的索引装进queue，同时记录新鲜橘子的数量，然后

边界情况：需要考虑网格内起初就没有腐烂橘子的情况，还有结束后新鲜橘子数量不为0时的情况

```C++
class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        queue<pair<int,int>>q;
        int dirs[4][2]={{0,1},{0,-1},{1,0},{-1,0}};
        int m=grid.size(),n=grid[0].size();
        int cnt=0;//新鲜橘子的数量
        for(int i=0;i<m;i++)
            for(int j=0;j<n;j++)
                if(grid[i][j]==2)//找到第一轮腐烂橘子
                    q.push({i,j});
                else if(grid[i][j]==1)
                    cnt++;
        if(q.empty()&&cnt)//如果没有腐烂橘子并且有新鲜橘子，则新鲜橘子不可能腐烂
            return -1;
        int ans=0;
        while(!q.empty())
        {
            //点睛
            int t=q.size();//遍历同一时间感染的橘子
            for(int k=0;k<t;k++)
            {
                pair<int,int>p=q.front();
                q.pop();
                for(auto dir:dirs)
                {
                    int x=p.first+dir[0];
                    int y=p.second+dir[1];
                    if(x>=0&&x<m&&y>=0&&y<n&&grid[x][y]==1)//找到新感染的橘子
                    {
                        grid[x][y]=2;
                        q.push({x,y});
                        cnt--;
                    }
                }
            }
            if(!q.empty())//如果当前轮有新感染的橘子，时间加一
                ans++;
        }
        if(cnt)//如果还有没被感染的新鲜橘子
            return -1;
        return ans;
    }
};
```

## 3、实现Trie（前缀数）

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260113223924977.png" alt="image-20260113223924977" style="zoom:80%;" />

解法：实际上就是实现一个功能较全的类，自己定义了一个容器。而本题的本质就是一个26叉树，每个节点有26个指向其它节点的指针，还有一个isend来表示是否为某字符串的结尾。

```C++
class Trie {
private:
bool isEnd;
Trie *next[26];

public:
    //初始化
    Trie() {
        isEnd=false;
        memset(next,0,sizeof(next));
    }
    
    void insert(string word) {
        //得到自己
        Trie *node = this;
        for(char c:word)
        {
            if(node->next[c-'a']==nullptr)
            {
                node->next[c-'a'] = new Trie();
            }
            //node往下走
            node = node->next[c-'a'];
        }
        node->isEnd=true;
    }
    
    bool search(string word) {
        Trie *node = this;
        for(char c:word)
        {
            node=node->next[c-'a'];
            if(node==nullptr)
            {
                return false;
            }
            
        }
            return node->isEnd;
    }
    
    bool startsWith(string prefix) {
        Trie *node = this;
        for(char c:prefix)
        {
            node=node->next[c-'a'];
            if(node==nullptr)
            {
                return false;
            }
            
        }
        return true;
    }
};

/**
 * Your Trie object will be instantiated and called as such:
 * Trie* obj = new Trie();
 * obj->insert(word);
 * bool param_2 = obj->search(word);
 * bool param_3 = obj->startsWith(prefix);
 */
```

# 回溯

### 模板

```c++
void backtracking(参数) {
    if (终止条件) {
        存放结果;
        return;
    }
    for (选择 : 本层集合中的元素) {
        处理节点;
        backtracking(路径, 选择列表); // 递归
        撤销处理; // 回溯
    }
}
```

## 1、子集

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260114200902792.png" alt="image-20260114200902792" style="zoom:80%;" />

解法：使用回溯法，无结束条件，每次递归都将path数组push输出结果中

```C++
class Solution {
public:
    vector<vector<int>> ans;
    vector<int> path;
    void backtracking(int stratIndex,vector<int>& nums)
    {
        ans.push_back(path);
        for(int i=stratIndex;i<nums.size();i++)
        {
            path.push_back(nums[i]);
            backtracking(i+1,nums);
            path.pop_back();
        }
    }

    vector<vector<int>> subsets(vector<int>& nums) {
        int stratIndex=0;
        backtracking(stratIndex,nums);
        return ans;
    }
};
```

## 2、全排列

![image-20260114201107868](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260114201107868.png)

解法：使用vector<int> path;记录当前收集的元素，当元素数量与原数组相同时就将其push到输出数组里。并且使用vector<bool> used；来记录当前元素是否存在于path中。然后使用回溯算法，将所有排列列举出来。

```C++
class Solution {
public:
    vector<vector<int>> ans;
    vector<int> path;
    
    int len;
    void backtracking(vector<int> &nums,vector<bool> &used)
    {
        len = nums.size();
        if(path.size()==len)
        {
            ans.push_back(path);
            return;
        }
        for(int i=0;i<len;i++)
        {
            if(used[i]==true)
                continue;
            used[i] = true;
            path.push_back(nums[i]);
            
            backtracking(nums,used);
            path.pop_back();
            used[i] = false;
        }
    }
    vector<vector<int>> permute(vector<int>& nums) {
        vector<bool> used(nums.size(),false);
        backtracking(nums,used);
        return ans;
    }
};
```

## 3、电话号码的字母组合

![image-20260114211129198](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260114211129198.png)

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260114211736217.png" alt="image-20260114211736217" style="zoom:50%;" />

解法：使用hashmap来装数字对应的字符串，并将所有可以组合的字符串装进change中，index表示本次递归需要遍历的字符串索引。

对于回溯算法，以以上图为例：因为每次递归，如果没满足return条件且满足循环条件，那么就会进入循环执行以下操作
for(char c:s)
{
      path.push_back(c);

其中s一定是本次要取元素的字符串，所以在backtracking(change,len,index+1);中index+1一定是下次可便利的集合的索引值。

同类型的题都是这样，就像上一题执行backtracking(nums,used);后会遍历给定的nums数组，因为下次递归需要取的元素的集合就是nums中为false元素。

```C++
class Solution {
public:
    unordered_map<char,string> infle{
        {'2',"abc"},
        {'3',"def"},
        {'4',"ghi"},
        {'5',"jkl"},
        {'6',"mno"},
        {'7',"pqrs"},
        {'8',"tuv"},
        {'9',"wxyz"}
    };
    vector<string> ans;
    vector<string> change;
    vector<char> path;

    void backtracking(vector<string> &change,int len,int index)
    {
        if(index==len)
        {
            string p = string(path.begin(),path.end());
            ans.push_back(p);
            return;
        }
        string s=change[index];
        for(char c:s)
        {
            path.push_back(c);
            backtracking(change,len,index+1);
            path.pop_back();
        }
    }

    vector<string> letterCombinations(string digits) {
        //len为字符串的数量
        int len = digits.size();
        //将digits对应的字符串全部存入change
        for(char c:digits)
        {
            change.push_back(infle[c]);
        }
        backtracking(change,len,0);
        return ans;
    }
};
```

## 4、组合总和

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260114215240179.png" alt="image-20260114215240179" style="zoom:80%;" />

解法：此题与子集题不同的就是输出条件和下次递归的集合，本题下次递归的集合从本次的索引开始，也就是下此递归不能遍历之前的元素。

```C++
class Solution {
public:
    vector<vector<int>> ans;
    vector<int> path;
    void DFS(int target,vector<int>& candidates,int stratIndex)
    {
        int all=0;
        for(int p:path)
        {
            all+=p;
        }
        if(all==target)
        {
            ans.push_back(path);
            return;
        }else if(all>target)
        {

            return;
        }
        for(int i=stratIndex;i<candidates.size();i++)
        {
            path.push_back(candidates[i]);
            DFS(target,candidates,i);
            path.pop_back();
        }
    }
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        DFS(target,candidates,0);
        return ans;
    }
};
```

## 5、括号生成

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260115202844523.png" alt="image-20260115202844523" style="zoom: 80%;" />

解法：当已使用的左括号数量open<n时就可以往里面添加左括号，当右括号数量小于左括号时，就可以添加右括号，每次到头就回溯，正好右括号的数量会被左括号数量限制，而出现这种非常巧妙的方法。

```C++
class Solution {
    // 回溯函数：生成所有有效的括号组合
    // ans: 存储所有有效结果的向量
    // cur: 当前正在构建的括号字符串
    // open: 当前已使用的左括号数量
    // close: 当前已使用的右括号数量
    // n: 括号对数（最终字符串长度应为2n）
    void backtrack(vector<string>& ans, string& cur, int open, int close, int n) {
        // 终止条件：当前字符串长度达到2n，说明已生成一个有效组合
        if (cur.size() == n * 2) {
            ans.push_back(cur);  // 将当前组合加入结果集
            return;
        }
        
        // 如果左括号使用量小于n，可以添加一个左括号
        if (open < n) {
            cur.push_back('(');  // 添加左括号
            backtrack(ans, cur, open + 1, close, n);  // 递归继续生成
            cur.pop_back();  // 回溯，移除刚才添加的左括号
        }
        
        // 如果右括号使用量小于左括号使用量，可以添加一个右括号
        // 这个条件确保了括号的合法性（不会出现多余的右括号）
        if (close < open) {
            cur.push_back(')');  // 添加右括号
            backtrack(ans, cur, open, close + 1, n);  // 递归继续生成
            cur.pop_back();  // 回溯，移除刚才添加的右括号
        }
    }
    
public:
    // 主函数：生成n对括号的所有有效组合
    vector<string> generateParenthesis(int n) {
        vector<string> result;  // 存储所有有效结果的向量
        string current;  // 当前构建的字符串
        backtrack(result, current, 0, 0, n);  // 从空字符串开始回溯
        return result;  // 返回所有有效括号组合
    }
};
```

## 6、分割回文串

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260115212747333.png" alt="image-20260115212747333" style="zoom:80%;" />

解法：此题与正常的不同，找组合时递归只能i+1，而字串遍历时不能存在{i，i+2}的组合，必须是连续的，所以使用如下方式来

```C++
class Solution {
private:
    vector<vector<string>> result;
    vector<string> path; // 放已经回文的子串
    void backtracking (const string& s, int startIndex) {
        // 如果起始位置已经大于s的大小，说明已经找到了一组分割方案了
        if (startIndex >= s.size()) {
            result.push_back(path);
            return;
        }
        for (int i = startIndex; i < s.size(); i++) {
            if (isPalindrome(s, startIndex, i)) {   // 是回文子串
                // 获取[startIndex,i]在s中的子串
                string str = s.substr(startIndex, i - startIndex + 1);
                path.push_back(str);
            } else {                                // 不是回文，跳过
                continue;
            }
            backtracking(s, i + 1); // 寻找i+1为起始位置的子串
            path.pop_back(); // 回溯过程，弹出本次已经添加的子串
        }
    }
    bool isPalindrome(const string& s, int start, int end) {
        for (int i = start, j = end; i < j; i++, j--) {
            if (s[i] != s[j]) {
                return false;
            }
        }
        return true;
    }
public:
    vector<vector<string>> partition(string s) {
        result.clear();
        path.clear();
        backtracking(s, 0);
        return result;
    }
};
```

# 二分查找

## 1、搜索插入位置

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260115215846499.png" alt="image-20260115215846499" style="zoom:80%;" />

```C++
class Solution {
public:
    int searchInsert(vector<int>& nums,int target) {
    int numsSize=nums.size();
    int left=0,right=numsSize-1;
    while(left<=right){
        int mid=(left+right)/2;
        if(nums[mid]<target){
            left=mid+1;
        }else{
            right=mid-1;
        }
    }
    return left;
}
};
```

## 2、搜索二维矩阵

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260115222700672.png" alt="image-20260115222700672" style="zoom:80%;" />

解法：先判断每一行的最后以元素，找到第一个大于target的数，并记录该数所在的行，然后二分查找该行。

```C++
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int c=matrix[0].size();
        int r=matrix.size();
        int i=0;
        while(i<r)
        {
            if(matrix[i][c-1]>=target)
            {
                break;
            }
            ++i;
        }
        if(i>=r)
            return false;
        int left=0,right=c-1;
        while(left<=right)
        {
            int mid=(left+right)/2;
            if(matrix[i][mid]<target)
                left=mid+1;
            else
                right=mid-1;
        }
        if(matrix[i][left]==target)
            return true;
        else
            return false;
    }
};
```



# 动态规划

## 爬楼梯

问题：每次只能上一节或者两节楼梯，那么n节楼梯有几种上法

解题思路：n节楼梯的爬法为n-1 + n-2.

```C++
class Solution {
public:
    int climbStairs(int n) {
        int p = 0, q = 0, r = 1;
        for (int i = 1; i <= n; ++i) {
            p = q; 
            q = r; 
            r = p + q;
        }
        return r;
    }
};
```

## 杨辉三角

解题思路，双循环，内层循环遍历vector数组中的元素，先将第一个和最后一个元素置为1，然后就是其它元素为左上角和右上角数的和。

```C++
class Solution {
public:
//numRows
    vector<vector<int>> generate(int n) {
        vector<vector<int>> a;
        for(int i=0;i<n;i++)
        {
            vector<int> nums;
            for(int j=0;j<=i;j++)
            {
                if(j==0||j==i){
                    nums.push_back(1);
                }else
                {
                    nums.push_back(a[i-1][j]+a[i-1][j-1]);
                }
            }
            a.push_back(nums);
            // nums.clear();
            // nums.shrink_to_fit();
        }
        return a;
    }
};

//相同思路的不同代码表示
class Solution {
public:
    vector<vector<int>> generate(int numRows) {
        vector<vector<int>> ret(numRows);
        for (int i = 0; i < numRows; ++i) {
            //重置第i个元素的大小
            ret[i].resize(i + 1);
            ret[i][0] = ret[i][i] = 1;
            for (int j = 1; j < i; ++j) {
                ret[i][j] = ret[i - 1][j] + ret[i - 1][j - 1];
            }
        }
        return ret;
    }
};
```

## 3、打家劫舍

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260117193335799.png" alt="image-20260117193335799" style="zoom:80%;" />

解法：假设dp[i]为0-i房间内可以偷取金额的最大值，那么在计算得到dp[i+1]时有两种情况：

1是偷i+1这个屋子，那么必不能偷i这个屋子，所有此时dp[i+1]=nums[i+1]+dp[i-1];
2是不透i+1这个屋子，则dp[i+1]=dp[i];

所以dp[i+1]=max(dp[i],nums[i+1]+dp[i-1])

```C++
class Solution {
public:
    int rob(vector<int>& nums) {
        if(nums.size()==0) return 0;
        if(nums.size()==1) return nums[0];
        vector<int> dp;
        dp.push_back(nums[0]);
        dp.push_back(max(nums[0],nums[1]));
        for(int i=2;i<nums.size();i++)
        {
            dp.push_back(max(dp[i-1],dp[i-2]+nums[i]));
        }
        return dp[nums.size()-1];
    }
};
```

## 4、完全平方数

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260118133154881.png" alt="image-20260118133154881" style="zoom:80%;" />

解法：就是一个完全背包问题，整数n就是背包的容量，完全平方数就是物品所占用容量
使用两个for循环，一个用来遍历背包，一个用来遍历所有的物品可能，

```C++
class Solution {
public:
    //dp[i]表示，背包容量为i时，存满背包所需要物品的最小数量
    int numSquares(int n) {
        vector<int> dp(n+1,INT_MAX);
        dp[0]=0;
        for(int i=0;i<n+1;i++)
        {   
            //j*j表示物品的重量
            for(int j=1;j*j<=i;j++)
            {
                //考虑存入的最后一个物品为任意一个的情况，
                dp[i] = min(dp[i-j*j]+1,dp[i]);
            }
        }
        return dp[n];
    }
};
```

## 5、零钱兑换

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260118141628994.png" alt="image-20260118141628994" style="zoom:80%;" />

解法：类化为背包问题，dp[i]表示背包空间为i时所需要的最小的物品数。

```C++
class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        vector<int> dp(amount+1,INT_MAX);
        dp[0] = 0;
        for(int i=0;i<=amount;i++)
        {
            for(int j=0;j<coins.size();j++)
            {
                if(i-coins[j]>=0&&dp[i-coins[j]]!=INT_MAX)
                {
                    dp[i] = min(dp[i],dp[i-coins[j]]+1);
                }
                // if(i-coins[j]>=0&&dp[i-coins[j]]!=INI_MAX)
                
            }
        }
        if(dp[amount]==INT_MAX) return -1;
        return dp[amount];
    }
};
```

## 6、最长递增子序列

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260118170139167.png" alt="image-20260118170139167" style="zoom:80%;" />

解法：<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260118170223437.png" alt="image-20260118170223437" style="zoom: 67%;" />

```C++
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int len = nums.size();
        //dp[i]表示i之前包括i的以nums[i]结尾的最长递增子序列的长度
        vector<int> dp(len+1,1);
        //使用result记录dp数组中最大的哪个序列长度
        int result=1;
        //则dp[i]就为遍历j属于（0，i-1）区间中最大的dp[j]再加上1;
        for(int i=1;i<len;i++)
        {
            for(int j=0;j<i;j++)
            {
                if(nums[i]>nums[j])
                {
                    dp[i]=max(dp[i],dp[j]+1);
                }
            }
            if(dp[i]>result) result = dp[i];
        }
        return result;
    }
};
```

## 7、单词拆分

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260118170536682.png" alt="image-20260118170536682" style="zoom:80%;" />

解法：dp[j]表示s中0~j-1的字串能否被wordDict中的单词拼出。

如果确定dp[j] 是true，且 [j, i] 这个区间的子串出现在字典里，那么dp[i]一定是true。（j < i ）。

所以递推公式是 if([j, i] 这个区间的子串出现在字典里 && dp[j]是true) 那么 dp[i] = true。

```C++
class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> wordHash(wordDict.begin(),wordDict.end());
        int n = s.size();
        vector<bool> dp(n+1,false);
        dp[0] = true;
        for(int i=1;i<=n;i++)
        {
            for(int j=0;j<i;j++)
            {
                string subs=s.substr(j,i-j);
                if(dp[j] && wordHash.find(subs)!=wordHash.end())
                {
                    dp[i] = true;
                    break;
                }   
            }
        }
        return dp[n];
    }
};
```

## 8、乘积最大子数组

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260118200345497.png" alt="image-20260118200345497" style="zoom:80%;" />

解法：使用两个dp数组，表示0~i范围内连续子数组的最大、最小乘积，每次更新都时由上一个dp[i-1]*nums[i]更新出来，确保dp数组内的值来自子数组的乘积。

```C++
class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int len=nums.size();
        //dp[i]数组表示在第i+1个元素之前的所有字串中的的最大或小乘积
        vector<int> maxdp(len);
        vector<int> mindp(len);
        int res=maxdp[0]=mindp[0]=nums[0];
        for(int i=1;i<len;i++)
        {
            if(nums[i]>0)
            {
                //使用maxdp[i-1]*nums[i]确保maxdp内的乘积值来自连续的数组
                maxdp[i] = max(maxdp[i-1]*nums[i],nums[i]);
                mindp[i] = min(mindp[i-1]*nums[i],nums[i]);
            }
            else
            {
                maxdp[i] = max(mindp[i-1]*nums[i],nums[i]);
                mindp[i] = min(maxdp[i-1]*nums[i],nums[i]);
            }
            res=max(res,maxdp[i]);
        }
        return res;
    }
};
```

## 9、分割等和子集

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260118211730640.png" alt="image-20260118211730640" style="zoom:80%;" />

真是不懂

```C++
class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int n =nums.size();
        int sum=0;
        for(int i=0;i<n;i++)
        {
            sum+=nums[i];
        }
        if(sum%2==1) return false;
        int target = sum/2;
        //dp[i]数组表示容量为i的背包所能装入的最大价值，而物品的容量和价值都是nums[i].
        //所以将背包装满就是最大价值
        vector<int> dp(10001,0);
        for(int i=0;i<n;i++)
        {
            // 每一个元素一定是不可重复放入，所以从大到小遍历
            for(int j=target;j>=nums[i];j--)
            {
                dp[j] = max(dp[j],dp[j-nums[i]]+nums[i]);
            }
        }
        if(dp[target]==target) 
            return true;
        else return false;
    }
};
```

# 多维动态规划

## 1、不同路径

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260118214347728.png" alt="image-20260118214347728" style="zoom:80%;" />

解法：dpij表示从0，0到i，j网格的路径数，则`dp[i][j] = dp[i - 1][j] + dp[i][j - 1]`

```C++
class Solution {
public:
    int uniquePaths(int m, int n) {
        vector<vector<int>> dp(m,vector<int>(n,0));

        for(int i=0;i<m;i++) dp[i][0]=1;
        for(int i=0;i<n;i++) dp[0][i]=1;

        for(int i=1;i<m;i++)
        {
            for(int j=1;j<n;j++)
            {
                dp[i][j] = dp[i-1][j]+dp[i][j-1];
            }
        }
        return dp[m-1][n-1];
    }
};
```

## 2、最小路径

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260118220251965.png" alt="image-20260118220251965" style="zoom:80%;" />

解法：dp数组表示从0，0到当前位置最小路径数字总和。则` dp[i][j] = min(dp[i-1][j],dp[i][j-1])+grid[i][j];`

```C++
class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        int m=grid.size(),n=grid[0].size();

        vector<vector<int>> dp(m,vector<int>(n));
        dp[0][0] = grid[0][0];
        for(int i=1;i<m;i++) dp[i][0] = dp[i-1][0]+grid[i][0];
        for(int i=1;i<n;i++) dp[0][i] = dp[0][i-1]+grid[0][i];
        for(int i=1;i<m;i++)
        {
            for(int j=1;j<n;j++)
            {
                dp[i][j] = min(dp[i-1][j],dp[i][j-1])+grid[i][j];
            }
        }
        return dp[m-1][n-1];
    }
};
```

## 3、最长回文子串

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260118223813579.png" alt="image-20260118223813579" style="zoom:80%;" />

解法，从内向外扩充法，保存扩充的最大的子串在父串中的左右索引，然后输出。

```C++
class Solution {
public:
    //注意能引用就引用，时间少，内存少
    pair<int,int> expandCenter(string &s,int left,int right)
    {
        while(left>=0&&right<s.size()&&s[left] == s[right])
        {
            --left;
            ++right;
        }
        return {left+1,right-1};
    }
    string longestPalindrome(string s) {
        int end=0,start=0;
        for(int i=0;i<s.size();i++)
        {
            auto [left1,right1] = expandCenter(s,i,i);
            auto [left2,right2] = expandCenter(s,i,i+1);
            if(right1-left1>end-start)
            {
                end = right1;
                start = left1;
            }
            if(right2-left2>end-start)
            {
                end = right2;
                start = left2;
            }
        }
        return s.substr(start,end-start+1);
    }
};
```



# 栈

## 每日温度

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260117154231735.png" alt="image-20260117154231735" style="zoom:80%;" />



```C++
//简单性能又好：使用栈来存储未找到下一个大于它的日期的索引，每次循环判断该天的温度是否大于栈顶元素索引指向的温度，大于的话就将当前温度的索引值减去栈顶元素值存入对应的answer中。
class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int len=temperatures.size();
        //初始化大小和元素
        vector<int> answer(len, 0);
        stack<int> nohome;
        for(int i=0;i<len;i++)
        {
            while(!nohome.empty()&&temperatures[i]>temperatures[nohome.top()])
            {
                answer[nohome.top()]=i-nohome.top();
                nohome.pop();
            }
            nohome.push(i);
        }
        return answer;
        
    }
};
//解法2；暴力解法，会导致超时。
class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int len=temperatures.size();
        //初始化大小和元素
        vector<int> answer(len, 0);
        
        for(int i=0;i<len;i++)
        {
            answer[i] = 0;
            for(int j=i+1;j<len;j++)
            {
                if(temperatures[j]>temperatures[i])
                {
                    //没有为answer分配空间，直接访问会报错
                    answer[i]=j-i;
                    break;
                }
                else
                    continue;
            }
        }
        return answer;
    }
};

```

## 字符串解码

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260117163156618.png" alt="image-20260117163156618" style="zoom:80%;" />

解法：使用num装本次中括号前的数字，s1为本次中括号内的字符串，但遍历到"["时，将两个数据分别压入对应的栈，直到碰到"]"，将nums中的栈顶元素取出作为循环次数，循环将s1字符串加到strs栈顶元素中。然后s1=strs.top();
                strs.pop();，最后返回s1即可。

```C++
class Solution {
public:
    string decodeString(string s) {
        int n = s.size();
        stack<int> nums;
        stack<string> strs;
        int num=0;
        string s1="";
        for(int i=0;i<n;i++)
        {
            if(s[i]>='0'&&s[i]<='9')
            {
                //记录数字
                num=num*10+s[i]-'0';
            }
            else if((s[i]>='a'&&s[i]<='z')||(s[i]>='A'&&s[i]<='Z'))
            {
                //记录字符串
                s1+=s[i];
            }
            else if(s[i]=='[')
            {
                nums.push(num);
                num=0;
                strs.push(s1);
                s1="";
            }
            else
            {
                int i=nums.top();
                nums.pop();
                for(int j=0;j<i;j++)
                {
                    strs.top()+=s1;
                }
                //此时s表示以此】结尾的中括号内的所有元素（并且计算了中括号前的倍数）
                s1=strs.top();
                strs.pop();
            }
        }
        return s1;
    }
};
```



## 有效的括号

解题思路：使用map哈希表记录各个括号的对应关系，然后遍历字符串，如果是左括号则入栈，右括号则拿出来栈顶元素与之对比，不匹配这返回false。

```C++
class Solution {
public:
    bool isValid(string s) {
        stack<char> sta;
        //使用map哈希表来表示左右括号的映射关系
        unordered_map<char,char> infle={{')','('},{']','['},{'}','{'}};

        //遍历string，如果是左括号，那就入栈
        for(int i=0;i<s.length();i++)
        {
            if(s[i]=='('||s[i]=='{'||s[i]=='[')
                sta.push(s[i]);
            else
            {
                if(sta.empty()){
                    return false;
                }
                char ch=sta.top();
                //注意通过键值访问对应元素应该用[]
                if(ch!=infle[s[i]])
                    return false;
                sta.pop();
            }
        }
        //注意判断最后栈是否为空，不为空说明也不对
        if(!sta.empty())
            return false;
        return true;
    }
};

//相同思路的不同解法
class Solution {
public:
    bool isValid(string s) {
        int n = s.size();
        if (n % 2 == 1) {
            return false;
        }

        unordered_map<char, char> pairs = {
            {')', '('},
            {']', '['},
            {'}', '{'}
        };
        stack<char> stk;
        for (char ch: s) {
            if (pairs.count(ch)) {
                if (stk.empty() || stk.top() != pairs[ch]) {
                    return false;
                }
                stk.pop();
            }
            else {
                stk.push(ch);
            }
        }
        return stk.empty();
    }
};
```

# 贪心算法

## 买卖股票的最佳时机

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260107220956274.png" alt="image-20260107220956274" style="zoom: 50%;" />

```C++
//第一种暴力解法，会超时
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        //使用一个数组来存储i个元素之后的最大值
        int maxpro=0;
        for(int i=0;i<prices.size();i++)
        {
            if((max(i,prices)-prices[i])>maxpro)
             maxpro=max(i,prices)-prices[i];
        }
        return maxpro;
    
    
    }
    int max(int i,vector<int> p)
    {
        int m=0;
        for(i;i<p.size();i++){
            if(p[i]>m)
                m=p[i];
        }
        return m;
    }
    
};

//第二种，只遍历一遍，遍历过程中记录已遍历的最低值，并将当前值减去最低值与记录中的最大利润进行比较，更新。
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        //将minnum取最大值，maxpro取0
        int maxpro=0,minnum=1e9;
        for(int p:prices)
        {
            maxpro = max(maxpro,p-minnum);
            //记录已遍历值中的最小值
            minnum = min(minnum,p);
        }
        return maxpro;
    }
};
```

## 2、跳跃游戏

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260121223429465.png" alt="image-20260121223429465" style="zoom:80%;" />

//自创解法：倒序遍历的方式，使用can来记录目前距离最后一个元素最远且能到达最后一个元素的索引，如果遍历到当前元素的值大于等于can与当前元素的距离，则更新can为当前元素。

```C++
class Solution {
public:
    bool canJump(vector<int>& nums) {
        int n = nums.size();
        int i = 1;
        if(n==1||n==0) return true;
        //编程最后一个元素的索引
        n=n-1;
        //记录从那个索引开始一定能到达最后一个元素
        int can= n;
        while(n-i>=0)
        {
            if(nums[n-i]>=can-n+i)
            {
                can=n-i;
            }
            ++i;
        }
        return can==0?true:false;
    }
};
```

# 技巧

## 只出现一次的数字

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260107224257885.png" alt="image-20260107224257885" style="zoom:50%;" />

```c++
//使用异或运算，相同的数字异或会变成0：a ^ a = 0
//0和任何数异或还是那个数：0 ^ a = a
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int ret = 0;
        for (auto e: nums) ret ^= e;
        return ret;
    }
};

//比较笨的解法，使用哈希表，删除重复出现的元素，最后返回哈希表中唯一的元素
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        unordered_set<int> n;
        for(int num:nums)
        {
            auto a=n.find(num);
            if(a!=n.end())
                n.erase(num);
            else
                n.insert(num);
        }
        return *n.begin();
    }
};
```

## 多数元素

<img src="C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260108202640459.png" alt="image-20260108202640459" style="zoom: 80%;" />

```c++
//解法1、使用哈希映射存储数字和数字出现的次数，然后找出最大的。
class Solution {
public:
    int majorityElement(vector<int>& nums) {
        unordered_map<int,int> m;
        int maxnums=0,fin=0;
        for(int n:nums)
        {
            ++m[n];
            if(m[n]>maxnums)
            {
                maxnums = m[n];
                fin = n;
            }
        }
        return fin;
    }
};
```

# 子串

![image-20260111154933748](C:\Users\Oilcake\AppData\Roaming\Typora\typora-user-images\image-20260111154933748.png)

解题思路：子串和也就是索引j-i之间的元素之和，因此可以使用pre[i]表示0-i之间所有元素的和，然后将该和为键值存入哈希表中，这样就可以边遍历，边寻找哈希表中是否存在pre[i]-k的和pre[j],然后计数。

```C++

class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        unordered_map<int,int> map;
        //一定不能少，因为当0-i个元素的和恰好为k时，需要在map中找到元素0才会使add+1。
        map[0]=1;
        int add=0;
        int pre = 0;
        for(auto &num:nums)
        {
            //先记录和的值
            pre+=num;
            if(map.find(pre-k)!=map.end())
                add+=map[pre-k];
            map[pre]++;
        }
        return add;
    }
};
```

