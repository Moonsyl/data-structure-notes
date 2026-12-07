#include <iostream>
#include <queue>
using namespace std;
#define MaxInt 32767
#define MVNum 100
#define OK 1
#define ERROR -1
typedef int Status;
typedef char vertexType;
typedef int ArcType;
// 边结点结构
typedef struct ArcNode {
	int adjvex;// 该边指向的顶点下标
	ArcType weight;// 边的权值
	struct ArcNode *nextarc;// 指向下一条边的指针
} ArcNode;
// 顶点结点结构
typedef struct VNode {
	vertexType data;// 顶点信息
	ArcNode *firstarc;// 指向第一条依附该顶点的边
} VNode,AdjList[MVNum]; // 顶点数组
// 邻接表总图结构
typedef struct {
	AdjList vertices;// 顶点数组
	int vexnum,arcnum;// 顶点数、边数
} ALGraph;
int visited[MVNum];// 标记顶点是否被访问，用于遍历
// 定位顶点：找到顶点v在数组中的下标，找不到返回ERROR
int LocatedVex(ALGraph G,vertexType v) {
	for(int i=0; i<G.vexnum; i++) {
		if(G.vertices[i].data==v) {
			return i;
		}
	}
	return ERROR;
}
// 创建无向网 UDN（带权无向图）
Status CreateUDN(ALGraph &G) {
	cin>>G.vexnum>>G.arcnum;
	for(int i=0; i<G.vexnum; i++) {
		cin>>G.vertices[i].data;
		G.vertices[i].firstarc=NULL;
	}
	vertexType v1,v2;
	ArcType w;
	for(int k=0; k<G.arcnum; k++) {
		cin>>v1>>v2>>w;
		int i=LocatedVex(G,v1);
		int j=LocatedVex(G,v2);
		if(i==ERROR||j==ERROR) return ERROR;
		ArcNode *p1=new ArcNode;
		p1->adjvex=j;
		p1->weight=w;
		p1->nextarc=G.vertices[i].firstarc;
		G.vertices[i].firstarc=p1;
		ArcNode *p2=new ArcNode;
		p2->adjvex=i;
		p2->weight=w;
		p2->nextarc=G.vertices[j].firstarc;
		G.vertices[j].firstarc=p2;
	}
	return OK;
}
// 创建有向网 DN（带权有向图）
Status CreateDN(ALGraph &G) {
	cin>>G.vexnum>>G.arcnum;
	for(int i=0; i<G.vexnum; i++) {
		cin>>G.vertices[i].data;
		G.vertices[i].firstarc=NULL;
	}
	vertexType v1,v2;
	ArcType w;
	for(int k=0; k<G.arcnum; k++) {
		cin>>v1>>v2>>w;
		int i=LocatedVex(G,v1);
		int j=LocatedVex(G,v2);
		if(i==ERROR||j==ERROR) return ERROR;
		ArcNode *p1=new ArcNode;
		p1->adjvex=j;
		p1->weight=w;
		p1->nextarc=G.vertices[i].firstarc;
		G.vertices[i].firstarc=p1;
	}
	return OK;
}
// 创建无向图 UDG(无权，权值默认置1)
Status CreateUDG(ALGraph &G) {
	cin>>G.vexnum>>G.arcnum;
	for(int i=0; i<G.vexnum; i++) {
		cin>>G.vertices[i].data;
		G.vertices[i].firstarc=NULL;
	}
	vertexType v1,v2;
	for(int k=0; k<G.arcnum; k++) {
		cin>>v1>>v2;
		int i=LocatedVex(G,v1);
		int j=LocatedVex(G,v2);
		if(i==ERROR||j==ERROR) return ERROR;
		ArcNode *p1=new ArcNode;
		p1->adjvex=j;
		p1->weight=1;
		p1->nextarc=G.vertices[i].firstarc;
		G.vertices[i].firstarc=p1;
		ArcNode *p2=new ArcNode;
		p2->adjvex=i;
		p2->weight=1;
		p2->nextarc=G.vertices[j].firstarc;
		G.vertices[j].firstarc=p2;
	}
	return OK;
}
// 创建有向图 DG（无权，权值默认置1）
Status CreateDG(ALGraph &G) {
	cin>>G.vexnum>>G.arcnum;
	for(int i=0; i<G.vexnum; i++) {
		cin>>G.vertices[i].data;
		G.vertices[i].firstarc=NULL;
	}
	vertexType v1,v2;
	for(int k=0; k<G.arcnum; k++) {
		cin>>v1>>v2;
		int i=LocatedVex(G,v1);
		int j=LocatedVex(G,v2);
		if(i==ERROR||j==ERROR) return ERROR;
		ArcNode *p1=new ArcNode;
		p1->adjvex=j;
		p1->weight=1;
		p1->nextarc=G.vertices[i].firstarc;
		G.vertices[i].firstarc=p1;
	}
	return OK;
}
// 打印邻接表
void PrintAdjList(ALGraph G) {
	for(int i=0; i<G.vexnum; i++) {
		cout<<G.vertices[i].data<<":";
		ArcNode *p=G.vertices[i].firstarc;
		while(p) {
			cout<<G.vertices[p->adjvex].data;
			cout<<"("<<p->weight<<")->";
			p=p->nextarc;
		}
		cout<<"~\n";
	}
}
// 深度优先递归访问单个顶点
void DFS(ALGraph G,int v) {
	cout<<G.vertices[v].data<<" ";
	visited[v]=1;// 标记已访问
	ArcNode *p=G.vertices[v].firstarc;
	// 沿着边依次访问未访问邻接点
	while(p) {
		int w=p->adjvex;
		if(!visited[w]) {
			DFS(G,w);
		}
		p=p->nextarc;
	}
}
// DFS遍历整个图（处理非连通图）
void DFSTraverse(ALGraph G) {
	for(int i=0; i<G.vexnum; i++) {
		visited[i]=0;// 访问标记初始化
	}
	cout<<"DFS遍历序列：";
	for(int i=0; i<G.vexnum; i++) {
		if(!visited[i]) {
			DFS(G,i);
		}
	}
	cout<<endl;
}
// 只从指定起点遍历，不处理非连通图！
void DFSTraverse1(ALGraph G, vertexType startV) {
	// 先全部重置访问标记
	for(int i=0; i<G.vexnum; i++) {
		visited[i]=0;
	}
	int v = LocatedVex(G, startV);
	if(v == ERROR) {
		cout << "该顶点不存在！\n";
		return;
	}
	cout<<"DFS遍历序列（仅从起点出发，不访问其他连通分量）：";
	DFS(G, v);
	cout<<endl;
}
// BFS广度优先遍历，队列实现
void BFSTraverse(ALGraph G) {
	queue<int> q;
	for(int i=0; i<G.vexnum; i++) {
		visited[i]=0;
	}
	cout<<"BFS遍历序列：";
	for(int i=0; i<G.vexnum; i++) {
		if(!visited[i]) {
			cout<<G.vertices[i].data<<" ";
			visited[i]=1;
			q.push(i);
			while(!q.empty()) {
				int u=q.front();
				q.pop();
				ArcNode *p=G.vertices[u].firstarc;
				// 邻接点入队
				while(p) {
					int w=p->adjvex;
					if(!visited[w]) {
						cout<<G.vertices[w].data<<" ";
						visited[w]=1;
						q.push(w);
					}
					p=p->nextarc;
				}
			}
		}
	}
	cout<<endl;
}
// 指定起点BFS，不处理其他连通分量
void BFSTraverse1(ALGraph G, vertexType startV) {
	queue<int> q;
	for(int i=0; i<G.vexnum; i++) {
		visited[i]=0;
	}
	int v = LocatedVex(G, startV);
	if(v == ERROR) {
		cout << "该顶点不存在！\n";
		return;
	}
	cout<<"BFS遍历序列（仅从起点出发，不访问其他连通分量）：";
	cout<<G.vertices[v].data<<" ";
	visited[v]=1;
	q.push(v);
	while(!q.empty()) {
		int u=q.front();
		q.pop();
		ArcNode *p=G.vertices[u].firstarc;
		while(p) {
			int w=p->adjvex;
			if(!visited[w]) {
				cout<<G.vertices[w].data<<" ";
				visited[w]=1;
				q.push(w);
			}
			p=p->nextarc;
		}
	}
	cout<<endl;
}
int main() {
	ALGraph G;
	int choose;
	while(1) {
		cout<<"=====邻接表创建图=====\n";
		cout<<"1. 创建无向网UDN\n";
		cout<<"2. 创建有向网DN\n";
		cout<<"3. 创建无向图UDG\n";
		cout<<"4. 创建有向图DG\n";
		cout<<"5. DFS深度优先遍历\n";
		cout<<"6. BFS广度优先遍历\n";
		cout<<"7. 打印邻接表\n";
		cout<<"8. DFS深度优先遍历(不考虑非连通部分)\n";
		cout<<"9. BFS广度优先遍历(不考虑非连通部分)\n";
		cout<<"0. 退出程序\n";
		cout<<"请输入选择：";
		cin>>choose;
		switch(choose) {
			case 1:
				CreateUDN(G);
				cout<<"【无向网邻接表】\n";
				PrintAdjList(G);
				break;
			case 2:
				CreateDN(G);
				cout<<"【有向网邻接表】\n";
				PrintAdjList(G);
				break;
			case 3:
				CreateUDG(G);
				cout<<"【无向图邻接表】\n";
				PrintAdjList(G);
				break;
			case 4:
				CreateDG(G);
				cout<<"【有向图邻接表】\n";
				PrintAdjList(G);
				break;
			case 5:
				DFSTraverse(G);
				break;
			case 6:
				BFSTraverse(G);
				break;
			case 7:
				PrintAdjList(G);
				break;
			case 8: {
				char st;
				cout << "请输入DFS起点顶点：";
				cin >> st;
				DFSTraverse1(G, st);
				break;
			}
			case 9: {
				char st;
				cout << "请输入BFS起点顶点：";
				cin >> st;
				BFSTraverse1(G, st);
				break;
			}
			case 0:
				return 0;
			default:
				cout<<"输入错误！\n";
		}
	}
	return 0;
}
