#include <stdio.h>
// astart数组：存放一号观测者每一段区间的起点，下标从1开始
long long astart[300005];
// aend数组：存放一号观测者每一段区间的终点
long long aend[300005];
// bstart数组：存放二号观测者每一段区间的起点（二号自己时钟）
long long bstart[300005];
// bend数组：存放二号观测者每一段区间的终点（二号自己时钟）
long long bend[300005];

int main()
{
    // n：一号区间总段数；m：二号区间总段数；
    int n, m;
    // 读取三个整数 n m
    scanf("%d %d ", &n, &m);

    // 循环读取一号观测者的n段区间，i从1到n
    for (int i = 1; i <= n; i = i + 1)
    {
        // 读取一号第i段的起点、终点
        scanf("%lld %lld", &astart[i], &aend[i]);
    }

    // 循环读取二号观测者的m段区间，j从1到m
    for (int j = 1; j <= m; j = j + 1)
    {
        // 读取二号第j段的起点、终点（二号时钟）
        scanf("%lld %lld", &bstart[j], &bend[j]);
    }

    // max：记录最长重合观测时长，初始值0，代表暂时没有重合
    long long max = 0;
    // posa：一号区间当前正在比较的下标，从第1段开始
    long long posa = 1;
    // posb：二号区间当前正在比较的下标，从第1段开始
    long long posb = 1;

    // 双索引循环：只要一号还有区间 并且 二号还有区间，就继续比较
    while (posa <= n && posb <= m)
    {
        // la：一号当前区间起点；ra：一号当前区间终点
        long long la = astart[posa];
        long long ra = aend[posa];
        // lb：二号当前区间起点；rb：二号当前区间终点（已经换算成一号时间）
        long long lb = bstart[posb];
        long long rb = bend[posb];

        // left：重合区间起点；right：重合区间终点
        long long left, right;

        // 求重合起点：两个起点里面，取更大的那个（左取大）
        if (la <= lb)
        {
            left = lb;
        }
        else
        {
            left = la;
        }

        // 求重合终点：两个终点里面，取更小的那个（右取小）
        if (ra <= rb)
        {
            right = ra;
        }
        else
        {
            right = rb;
        }

        // 区间是左闭右开 [l , r)，只有 right > left，才有有效重合长度
        if (right > left)
        {
            // 计算当前重合区间的长度
            long long len0 = right - left;
            // 如果当前长度比之前记录的最大值更大，更新最大值
            if (len0 > max)
            {
                max = len0;
            }
        }

        // 移动索引规则：哪个区间先结束（终点更小），哪个索引往后走
        if (ra < rb)
        {
            // 一号这段更早结束，它不会再和二号后面区间相交，看下一段一号
            posa = posa + 1;
        }
        else
        {
            // 二号这段更早结束，它不会再和一号后面区间相交，看下一段二号
            posb = posb + 1;
        }
    }

    // 输出最长重合时长
    printf("%lld", max);
    return 0;
}