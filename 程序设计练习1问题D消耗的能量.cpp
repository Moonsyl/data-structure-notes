#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef long long ll;
int n, m;
int a[1005][1005];
int vis[1005][1005];
typedef struct {
    int x, y;
} Node;
Node q[1000005];
int qh, qt;
int dx[] = {-1,1,0,0};
int dy[] = {0,0,-1,1};
int check(int limit)
{
    memset(vis, 0, sizeof(vis));
    qh = qt = 0;
    for(int j = 0; j < m; j++)
    {
        if(a[0][j] <= limit)
        {
            q[qt++] = (Node){0, j};
            vis[0][j] = 1;
        }
    }
    while(qh < qt)
    {
        Node cur = q[qh++];
        if(cur.x == n-1) return 1;
        for(int d = 0; d < 4; d++)
        {
            int nx = cur.x + dx[d];
            int ny = cur.y + dy[d];
            if(nx >=0 && nx < n && ny >=0 && ny < m && !vis[nx][ny] && a[nx][ny] <= limit)
            {
                vis[nx][ny] = 1;
                q[qt++] = (Node){nx, ny};
            }
        }
    }
    return 0;
}
int main()
{
    scanf("%d%d", &n, &m);
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
        {
            scanf("%d", &a[i][j]);
        }
    }
    int l = 0, r = 1000;
    int ans = 1000;
    while(l <= r)
    {
        int mid = (l + r)/2;
        if(check(mid))
        {
            ans = mid;
            r = mid - 1;
        }
        else
        {
            l = mid + 1;
        }
    }
    printf("%d\n", ans);
    return 0;
}

