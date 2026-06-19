#include<cstdio>
#include<unordered_set>
#include<vector>
#include<cmath>

using namespace std;
const double eps = 1e-8;
const long long SCALE = 1000000;

struct Point {
    double x, y;
    Point(double x=0, double y=0):x(x),y(y){}

    bool operator==(const Point& other) const {
        return fabs(x - other.x) < eps && fabs(y - other.y) < eps;
    }
};

struct Hash2D
{
    size_t operator()(const Point& p) const
    {
        long long ix = llround(p.x * SCALE);
        long long iy = llround(p.y * SCALE);
        return hash<long long>()(ix) ^ (hash<long long>()(iy) << 1);
    }
};

Point LeftTurn(Point point, Point pivot)
{
    double dx = point.x - pivot.x, dy = point.y - pivot.y;
    Point ans(pivot.x-dy, pivot.y+dx);
    return ans;
}

Point RightTurn(Point point, Point pivot)
{
    double dx = point.x - pivot.x, dy = point.y - pivot.y;
    Point ans(pivot.x+dy, pivot.y-dx);
    return ans;
}

void PrintSquare(Point p1, Point p2, Point p3, Point p4)
{
    printf("A Square:\n");
    printf("point 1: (%.1lf, %.1lf)\n", p1.x, p1.y);
    printf("point 2: (%.1lf, %.1lf)\n", p2.x, p2.y);
    printf("point 3: (%.1lf, %.1lf)\n", p3.x, p3.y);
    printf("point 4: (%.1lf, %.1lf)\n", p4.x, p4.y);
}

int main()
{
    int n;
    double x, y;
    while(scanf("%d", &n) && n != 0)
    {
        vector<Point> pts;
        unordered_set<Point, Hash2D> hashtable;
        for(int i = 0; i < n; i++)
        {
            scanf("%lf%lf", &x, &y);
            Point pt(x, y);
            pts.push_back(pt);
            hashtable.insert(pt);
        }
        int ans = 0;
        for(int i = 0; i < pts.size(); i++)
        {
            for(int j = 0; j < pts.size(); j++)
            {
                if(i == j) continue;
                Point A = pts[i], B = pts[j];
                Point D = LeftTurn(B, A);
                Point C = RightTurn(A, B);
                if(hashtable.find(D) != hashtable.end() && 
                   hashtable.find(C) != hashtable.end())
                {
                    // PrintSquare(A, B, C, D);
                    ans++;
                }
            }
        }
        printf("%d\n", ans / 4);
    }
    return 0;
}
/*
4
1 0
0 1
1 1
0 0
9
0 0
1 0
2 0
0 2
1 2
2 2
0 1
1 1
2 1
4
-2 5
3 7
0 0
5 2
0
*/