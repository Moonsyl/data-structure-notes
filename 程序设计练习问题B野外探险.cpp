#include <stdio.h>
#include <stdlib.h>
#define MAXN 50010
long long H[MAXN];
int N, D;
int check(long long limit)
{
    int idx = 0;
    long long pre = 0;
    for(int day = 0; day < D; day++)
    {
        long long need = limit - pre / 2;
        long long sum_today = 0;
        if(need > 0)
        {
            while(idx < N && sum_today < need)
            {
                sum_today += H[idx];
                idx++;
            }
        }
        long long now = pre / 2 + sum_today;
        pre = now;
    }
    return idx >= N;
}

int main()
{
    scanf("%d%d", &N, &D);
    for(int i = 0; i < N; i++)
    {
        scanf("%lld", &H[i]);
    }
    long long l = 1;
    long long r = 1e12;
    long long ans = 0;
    while(l <= r)
    {
        long long mid = l + (r - l)/2;
        if(check(mid))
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

