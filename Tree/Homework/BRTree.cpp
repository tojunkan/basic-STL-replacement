#include<iostream>
#include<set>
using namespace std;
typedef long long ll;

struct Person
{
    ll power;
    int id;
    bool operator<(const Person& b)const
    {
        return power < b.power;
    }
};

set<Person> s;

int main()
{
    int n;
    cin >> n;
    // 初始默认会员
    s.insert({1000000000LL, 1});
    
    while(n--)
    {
        int id; ll p;
        cin >> id >> p;
        auto it = s.lower_bound({p, 0});
        int resId;
        ll minGap = 1e18;
        
        // 先判断后继
        if(it != s.end())
        {
            minGap = it->power - p;
            resId = it->id;
        }
        // 再判断前驱
        if(it != s.begin())
        {
            auto pre = prev(it);
            ll gap = p - pre->power;
            // 差值更小，选前驱；相等也选更小战力
            if(gap <= minGap)
                resId = pre->id;
        }
        cout << id << " " << resId << "\n";
        s.insert({p, id});
    }
    return 0;
}