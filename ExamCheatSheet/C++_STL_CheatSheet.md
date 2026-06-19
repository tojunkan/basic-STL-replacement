# C++ STL 数据结构与算法 上机考试 Cheat Sheet

## 零、C vs C++ 快速入门（会 C 的人看这就够了）

```cpp
// 万能头文件 —— 包含所有 STL，考试直接用它
#include <bits/stdc++.h>
using namespace std;

// 输入输出 —— scanf/printf 你熟悉且快，cin/cout 也行
int n; scanf("%d", &n); printf("%d\n", n);   // C风格
cin >> n; cout << n << endl;                  // C++链式风格
ios::sync_with_stdio(false); cin.tie(0);      // 加速cin/cout（务必加在main开头）

// 引用 —— C++独有，不用写*了！
void my_swap(int &a, int &b) { int t=a; a=b; b=t; }

// auto —— 自动推导类型
auto it = s.begin();           // 不用写那么长的类型名
for (auto &x : vec) { ... }    // 范围for循环，遍历容器
for (auto &[k, v] : mp) { ... }  // C++17 结构化绑定（map遍历神器）

// 结构体 —— C++里可以直接当类型用，不用typedef
struct Point { int x, y; };
Point p = {1, 2};
```

---

## 一、vector —— 你最常用的动态数组

```cpp
#include <vector>
vector<int> v;                    // 空
vector<int> v(10);                // 10个元素，默认0
vector<int> v(10, 5);             // 10个元素，各为5
vector<int> v = {1, 2, 3};        // 初始化列表
vector<vector<int>> g(n);         // 邻接表（n个空vector）

// ===== 元素操作 =====
v.push_back(x);                   // 尾增 O(1)
v.pop_back();                     // 尾删 O(1)
v.size();                         // 元素数
v.empty();                        // 判空 → bool
v.clear();                        // 清空
v.front();   v.back();            // 首/尾元素
v[i];                             // 下标访问（不检查越界）
v.at(i);                          // 下标访问（越界抛异常）

// ===== 插入/删除（O(n)，少用）=====
v.insert(v.begin() + i, x);       // 在位置i前插入
v.erase(v.begin() + i);           // 删除位置i

// ===== 排序 =====
sort(v.begin(), v.end());                      // 升序
sort(v.begin(), v.end(), greater<int>());       // 降序
sort(v.begin(), v.end(), [](int a,int b){       // 自定义
    return abs(a) < abs(b);                     // 按绝对值升序
});

// ===== 去重（先排序！）=====
sort(v.begin(), v.end());
v.erase(unique(v.begin(), v.end()), v.end());

// ===== 二分查找（必须已排序！）=====
bool ok = binary_search(v.begin(), v.end(), x);  // 是否存在
auto it = lower_bound(v.begin(), v.end(), x);    // 第一个>=x的位置
auto it = upper_bound(v.begin(), v.end(), x);    // 第一个>x的位置
int idx = lower_bound(v.begin(), v.end(), x) - v.begin();  // 转下标
```

**应用：** 邻接表、DP数组、排序二分、动态序列

---

## 二、stack / queue

```cpp
#include <stack>
stack<int> s;
s.push(x);    s.pop();          // pop()返回void！！
s.top();                        // 访问栈顶（不弹出）
s.size();     s.empty();

#include <queue>
queue<int> q;
q.push(x);    q.pop();          // pop()返回void！！
q.front();                      // 队首
q.back();                       // 队尾
q.size();     q.empty();

// ★重要：要取栈顶/队首的值，先 top/front，再 pop
int x = s.top(); s.pop();       // ✅
int x = q.front(); q.pop();     // ✅
```

**应用：** stack→括号匹配、DFS非递归、单调栈；queue→BFS

---

## 三、priority_queue —— 优先队列（堆）

```cpp
#include <queue>

// 默认大根堆（最大值在top）
priority_queue<int> pq;

// 小根堆（最小值在top）—— 3种写法
priority_queue<int, vector<int>, greater<int>> pq;     // 1.标准
// 2.存负数：pq.push(-x); 取出时 -pq.top()
// 3.重载：struct Node{int x;}; bool operator<(Node a,Node b){return a.x>b.x;}

pq.push(x);   pq.pop();        // pop()返回void！！
pq.top();                       // 访问堆顶（不弹出）
pq.size();    pq.empty();

// pair 的 priority_queue：默认按 first 排序
priority_queue<pair<int,int>> pq;  // 按first大根堆
// 小根堆pair
priority_queue<pair<int,int>, vector<pair<int,int>>,
               greater<pair<int,int>>> pq;
```

**应用：** Dijkstra（小根堆 pair<dist,node>）、贪心（合并果子 P1090）、Top-K、动态中位数（对顶堆）

---

## 四、set / multiset —— 有序集合 O(log n)

```cpp
#include <set>
set<int> s;            // 有序不重复
multiset<int> ms;      // 有序可重复

s.insert(x);           // 插入 O(log n)
s.erase(x);            // 删除 O(log n)
s.erase(it);           // 删迭代器（multiset用这个只删一个）
s.count(x);            // 计数（set只返回0或1）
auto it = s.find(x);   // 返回迭代器，找不到返回 s.end()
s.size(); s.empty(); s.clear();

// ★ 核心：查前后继
auto it = s.lower_bound(x);    // >= x 的最小元素
auto it = s.upper_bound(x);    // > x 的最小元素
auto it = prev(s.lower_bound(x)); // < x 的最大元素

// 遍历区间 [L, R]
for (auto it = s.lower_bound(L); it != s.upper_bound(R); ++it) { ... }

// 安全删除（遍历时删元素）
for (auto it = s.begin(); it != s.end(); ) {
    if (条件) it = s.erase(it);   // C++11，erase返回下一个
    else ++it;
}
```

**经典题：** P2234 营业额统计 —— 插入前 lower_bound 找最近元素

---

## 五、map / unordered_map —— 键值映射

```cpp
#include <map>
#include <unordered_map>

map<string, int> mp;              // 有序，红黑树 O(log n)
unordered_map<string, int> ump;   // 无序，哈希 O(1) 平均

// ===== 插入/赋值 =====
mp["alice"] = 100;                // 直接赋值（key不存在则自动创建！）
mp.insert({"bob", 90});           // 插入（已存在则不覆盖）

// ===== 查找 =====
if (mp.count("alice")) ...        // 是否存在（0/1）
if (mp.find("bob") != mp.end()) ...

// ===== 遍历 =====
for (auto &[key, val] : mp)       // C++17结构化绑定
    cout << key << " " << val;
for (auto &p : mp)                // 老式
    cout << p.first << " " << p.second;

// ===== 删除 =====
mp.erase("key");

// ===== 计数模式 =====
map<string, int> cnt;
for (auto &w : words) cnt[w]++;   // 不存在自动创建=0

// ===== 复杂映射 =====
map<string, vector<int>> idx;     // 单词→出现位置列表
map<int, pair<long long, int>>;   // seat→{exam_id, test_seat}
```

**用 map 还是 unordered_map？** 需要有序遍历→map；只查不遍历→unordered_map(O(1))

---

## 六、string

```cpp
#include <string>
string s = "hello";
s.length();  s.size();         // 长度（一样）
s.empty();                     // 判空
s += " world";                 // 拼接
s.push_back('!');              // 加字符
s.substr(pos, len);            // 子串（从pos开始长len）
s.substr(pos);                 // 从pos到末尾
s.find("ll");                  // 查找，返回位置或 string::npos
s.rfind("l");                  // 反向查找
s == "hi";    s < "zz";        // 直接比字典序
s.compare(str);                // -1/0/1
int x = stoi("123");           // string→int
string s = to_string(456);     // int→string
```

---

## 七、常用 algorithm

```cpp
#include <algorithm>

sort(v.begin(), v.end());                 // 升序 O(n log n)
sort(v.begin(), v.end(), greater<>());    // 降序
reverse(v.begin(), v.end());              // 反转

lower_bound(v.begin(), v.end(), x);       // 第一个>=x
upper_bound(v.begin(), v.end(), x);       // 第一个>x

int cnt = count(v.begin(), v.end(), x);   // 计数
auto it = find(v.begin(), v.end(), x);    // 查找 O(n)
int mx = *max_element(v.begin(), v.end());// 最大值

// 全排列 —— 必须先sort！
sort(v.begin(), v.end());
do { /* 处理 */ } while (next_permutation(v.begin(), v.end()));

int g = __gcd(a, b);                      // C++17 最大公约数
int l = lcm(a, b);                        // C++17 最小公倍数
// 手写：int gcd(int a,int b){return b?gcd(b,a%b):a;}
```

---

## 八、deque & pair

```cpp
#include <deque>
deque<int> dq;
dq.push_front(x);  dq.push_back(x);
dq.pop_front();    dq.pop_back();
dq.front();        dq.back();
// 滑动窗口最值用deque维护单调性

// pair
pair<int, int> p = {1, 2};        // 或 make_pair(1, 2)
p.first;   p.second;
typedef pair<int,int> pii;        // 缩写
// 比较：先比first，相等再比second
```

---

## 九、各容器选型速查

| 需求 | 容器 | 复杂度 |
|------|------|:---:|
| 动态数组、下标访问 | `vector` | O(1) |
| 栈 | `stack` | O(1) |
| 队列/BFS | `queue` | O(1) |
| 最大/最小值 | `priority_queue` | O(log n) |
| 有序+去重 | `set` | O(log n) |
| 有序+可重复 | `multiset` | O(log n) |
| 查前后继 | `set` lower_bound | O(log n) |
| 键值映射、计数 | `map`/`unordered_map` | O(log n)/O(1) |
| 只判存在无值 | `set`/`unordered_set` | — |
| O(1)查、不关心序 | `unordered_map`/`unordered_set` | O(1) |
| 排序+去重 | sort+unique+erase | O(n log n) |
| 全排列 | `next_permutation` | O(n!) |
| 滑动窗口 | `deque` | O(n) |

---

## 十、常见坑

```cpp
// 1. pop()不返回值！！
int x = pq.top(); pq.pop();   // ✅
int x = q.front(); q.pop();   // ✅

// 2. map用[]访问不存在的key会自动创建
if (mp.count(k)) ...          // ✅ 安全
if (mp.find(k)!=mp.end()) ... // ✅ 安全

// 3. multiset.erase(值)会删掉所有该值
ms.erase(ms.find(x));         // ✅ 只删一个

// 4. set迭代器失效
it = s.erase(it);             // ✅ C++11 erase返回下一个

// 5. priority_queue默认大根堆！top是最大值！
// 小根堆：priority_queue<int,vector<int>,greater<int>>

// 6. 迭代器不能用 < 比大小，用 !=
for (auto it=v.begin(); it!=v.end(); ++it) // ✅
// for (auto it=v.begin(); it<v.end(); ++it)  // ❌ set/map不行
```

---

## 十一、经典模板

### BFS 最短路
```cpp
int bfs(int sx, int sy, int n, int m) {
    queue<pair<int,int>> q; q.push({sx,sy});
    vector<vector<int>> dist(n, vector<int>(m, -1)); dist[sx][sy] = 0;
    int dx[] = {0,1,0,-1}, dy[] = {1,0,-1,0};
    while (!q.empty()) {
        auto [x,y] = q.front(); q.pop();
        for (int d=0; d<4; d++) {
            int nx=x+dx[d], ny=y+dy[d];
            if (nx<0||nx>=n||ny<0||ny>=m||dist[nx][ny]!=-1) continue;
            // if (grid[nx][ny]=='#') continue;  // 障碍
            dist[nx][ny] = dist[x][y] + 1;
            q.push({nx,ny});
        }
    }
    return dist[tx][ty];
}
```

### Dijkstra（邻接表+小根堆）
```cpp
vector<pair<int,int>> g[N];  // g[u] = {v, weight}
int dijkstra(int s, int t, int n) {
    vector<int> dist(n+1, 0x3f3f3f3f); dist[s] = 0;
    priority_queue<pair<int,int>, vector<pair<int,int>>,
                   greater<>> pq; pq.push({0,s});
    while (!pq.empty()) {
        auto [d,u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        for (auto [v,w] : g[u])
            if (dist[v] > dist[u] + w)
                dist[v] = dist[u] + w, pq.push({dist[v],v});
    }
    return dist[t];
}
```

### 动态中位数——对顶堆（P1168）
```cpp
priority_queue<int> L;  // 大根堆（小的那半）
priority_queue<int, vector<int>, greater<int>> R; // 小根堆（大的那半）
for (int x : a) {
    if (L.empty() || x <= L.top()) L.push(x);
    else R.push(x);
    // 平衡：L.size == R.size 或 L.size == R.size+1
    if (L.size() > R.size()+1) { R.push(L.top()); L.pop(); }
    if (R.size() > L.size())   { L.push(R.top()); R.pop(); }
    printf("%d\n", L.top());  // 中位数
}
```

### 哈夫曼/合并果子（P1090）
```cpp
priority_queue<int, vector<int>, greater<int>> pq;
for (int x : a) pq.push(x);
int ans = 0;
while (pq.size() > 1) {
    int a = pq.top(); pq.pop();
    int b = pq.top(); pq.pop();
    ans += a + b; pq.push(a + b);
}
```

### 逆序对（离散化 + BIT）
```cpp
// 离散化：把值映射到 1..N
vector<int> vals(a.begin(), a.end());
sort(vals.begin(), vals.end());
vals.erase(unique(vals.begin(), vals.end()), vals.end());
long long ans = 0;
for (int x : a) {
    int id = lower_bound(vals.begin(), vals.end(), x)-vals.begin() + 1;
    ans += query(N) - query(id);  // 已出现且大于x的个数
    update(id, 1);
}
```

---

## 十二、时间复杂度速查

| N | 允许 | 算法 |
|:---:|:---:|------|
| ≤10 | O(N!) | 全排列 |
| ≤20 | O(2^N) | 子集枚举、状压DP |
| ≤100 | O(N³) | Floyd |
| ≤500 | O(N³) | 区间DP（可能卡常） |
| ≤5000 | O(N²) | DP、朴素LIS |
| ≤10^5 | O(N log N) | sort+贪心、BIT、Dijkstra |
| ≤10^6 | O(N) | 双指针、桶排、前缀和 |
| ≤10^7 | O(N) | 线性筛、快读 |

**记住：10^5 → sort 很安全；10^6 → O(n) 可以，sort 勉强；10^7以上 → 必须O(n)**
