#include <stdio.h>
#include <stdlib.h>
typedef long long ll;
int n;
ll m;
ll a[55];
int check(ll x)
{
    ll sum_need = 0;
    for(int i = 0; i < n; i++)
    {
        if(a[i] < x)
        {
            sum_need += x - a[i];
        }
    }
	if(sum_need <= m && sum_need <= x)
        return 1;
    return 0;
}

int main()
{
    scanf("%d%lld", &n, &m);
    for(int i = 0; i < n; i++)
    {
        scanf("%lld", &a[i]);
    }
    ll l = 0;
    ll r = 1e18;
    ll ans = 0;
    while(l <= r)
    {
        ll mid = l + (r - l)/2;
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

