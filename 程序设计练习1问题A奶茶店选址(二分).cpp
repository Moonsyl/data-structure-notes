#include <stdio.h>
#include <stdlib.h>
#define MAX 1000005
long long p[MAX];
int n, k;
int check(long long d)
{
    int cnt = 1;
    long long last = p[0];
    for (int i = 1; i < k; i++)
    {
        if (p[i] - last >= d)
        {
            cnt++;
            last = p[i];
            if (cnt >= n)
                return 1;
        }
    }
    return cnt >= n;
}
int cmp(const void *a, const void *b)
{
    long long x = *(long long *)a;
    long long y = *(long long *)b;
    if (x < y) return -1;
    else if (x > y) return 1;
    return 0;
}
int main()
{
    int p1;
    scanf("%d %d %d", &n, &k, &p1);
    p[0] = p1;
    for (int i = 1; i < k; i++)
    {
        long long prev = p[i - 1];
        long long add = (prev * 2357 + 137) % 10 + 1;
        p[i] = prev + add;
    }
    qsort(p, k, sizeof(long long), cmp);
    long long l = 1;
    long long r = p[k - 1] - p[0];
    long long ans = 0;
    while (l <= r)
    {
        long long mid = l + (r - l) / 2;
        if (check(mid))
        {
            ans = mid;
            l = mid + 1;
        }
        else
        {
            r = mid - 1;
        }
    }
    printf("%lld\n", ans);
    return 0;
}

