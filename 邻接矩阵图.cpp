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
typedef struct {
	vertexType vexs[MVNum];
	ArcType arcs[MVNum][MVNum];
	int vexnum,arcnum;
} AMGraph;
int visited[MVNum];  // 访问标记数组，1代表已经访问，0未访问
int LocateVex(AMGraph G,vertexType v) {
	for(int i=0; i<G.vexnum; i++) {
		if(G.vexs[i]==v)
			return i;
	}
	return ERROR;
}
Status CreateUDN(AMGraph &G) {
	cin>>G.vexnum>>G.arcnum;
	for(int i=0; i<G.vexnum; i++) {
		cin>>G.vexs[i];
	}
	for(int i=0; i<G.vexnum; i++) {
		for(int j=0; j<G.vexnum; j++) {
			G.arcs[i][j]=MaxInt;
		}
	}
	vertexType v1,v2;
	int w;
	for(int k=0; k<G.arcnum; k++) {
		cin>>v1>>v2>>w;
		int i=LocateVex(G,v1);
		int j=LocateVex(G,v2);
		if(i==ERROR||j==ERROR) return ERROR;
		G.arcs[i][j]=w;
		G.arcs[j][i]=G.arcs[i][j];
	}
	return OK;
}
Status CreateDN(AMGraph &G) {
	cin>>G.vexnum>>G.arcnum;
	for(int i=0; i<G.vexnum; i++) {
		cin>>G.vexs[i];
	}
	for(int i=0; i<G.vexnum; i++) {
		for(int j=0; j<G.vexnum; j++) {
			G.arcs[i][j]=MaxInt;
		}
	}
	vertexType v1,v2;
	int w;
	for(int k=0; k<G.arcnum; k++) {
		cin>>v1>>v2>>w;
		int i=LocateVex(G,v1);
		int j=LocateVex(G,v2);
		if(i==ERROR||j==ERROR) return ERROR;
		G.arcs[i][j]=w;
	}
	return OK;
}
Status CreateUDG(AMGraph &G) {
	cin>>G.vexnum>>G.arcnum;
	for(int i=0; i<G.vexnum; i++) {
		cin>>G.vexs[i];
	}
	for(int i=0; i<G.vexnum; i++) {
		for(int j=0; j<G.vexnum; j++) {
			G.arcs[i][j]=0;
		}
	}
	vertexType v1,v2;
	for(int k=0; k<G.vexnum; k++) {
		cin>>v1>>v2;
		int i=LocateVex(G,v1);
		int j=LocateVex(G,v2);
		if(i==ERROR||j==ERROR) return ERROR;
		G.arcs[i][j]=1;
		G.arcs[j][i]=G.arcs[i][j];
	}
	return OK;
}
Status CreateDG(AMGraph &G) {
	cin>>G.vexnum>>G.arcnum;
	for(int i=0; i<G.vexnum; i++) {
		cin>>G.vexs[i];
	}
	for(int i=0; i<G.vexnum; i++) {
		for(int j=0; j<G.vexnum; j++) {
			G.arcs[i][j]=0;
		}
	}
	vertexType v1,v2;
	for(int k=0; k<G.vexnum; k++) {
		cin>>v1>>v2;
		int i=LocateVex(G,v1);
		int j=LocateVex(G,v2);
		if(i==ERROR||j==ERROR) return ERROR;
		G.arcs[i][j]=1;
	}
	return OK;
}
void PrintAM(AMGraph G,int flag) {
	for(int i=0; i<G.vexnum; i++) {
		for(int j=0; j<G.vexnum; j++) {
			if(flag == 1 &&G.arcs[i][j]==MaxInt) {
				cout<<"~\t";
			} else {
				cout<<G.arcs[i][j]<<"\t";
			}
		}
		cout<<endl;
	}
}
void DFS(AMGraph G,int v) {
	cout<<G.vexs[v]<<" ";
	visited[v]=1;
	for(int j=0; j<G.vexnum; j++) {
		// 判断v到j是否存在边：普通图是1，网是不等于MaxInt
		bool edgeExist=false;
		if(G.arcs[v][j]!=MaxInt&&G.arcs[v][j]!=0) {
			edgeExist=true;
		}
		if(edgeExist&&!visited[j]) {
			DFS(G,j);
		}
	}
}
void DFSTraverse(AMGraph G) {
	for(int i = 0; i < G.vexnum; i++)
		visited[i] = 0;
	cout << "DFS遍历序列：";
	for(int i=0; i<G.vexnum; i++) {
		if(!visited[i]) {
			DFS(G,i);
		}
	}
	cout<<endl;
}
void BFSTraverse(AMGraph G){
	queue<int> q;
	for(int i=0;i<G.vexnum;i++){
		visited[i]=0;
	}
	cout<<"BFS遍历序列：";
	for(int i=0;i<G.vexnum;i++){
		if(!visited[i]){
			cout<<G.vexs[i]<<" ";
			visited[i]=1;
			q.push(i);
			while(!q.empty()){
				int u=q.front();
				q.pop();
				for(int j=0;j<G.vexnum;j++){
					bool edgeExist=false;
					if(G.arcs[u][j]!=MaxInt&&G.arcs[u][j]!=0){
						edgeExist=true;
					}
					if(edgeExist&&!visited[j]){
						cout<<G.vexs[j]<<" ";
						visited[j]=1;
						q.push(j);
					}
				}
			}
		}
	}
	cout<<endl;
}
int main() {
	AMGraph G;
	int choose;
	while(1)  // 加上循环，菜单反复出现
	{
		cout<<"=====邻接矩阵创建图=====\n";
		cout<<"1. 创建无向网UDN\n";
		cout<<"2. 创建有向网DN\n";
		cout<<"3. 创建无向图UDG\n";
		cout<<"4. 创建有向图DG\n";
		cout<<"5. DFS深度优先遍历\n";
		cout<<"6. BFS广度优先遍历\n";
		cout<<"0. 退出程序\n";  // 加一个退出选项
		cout<<"请输入选择：";
		cin>>choose;
		switch(choose) {
			case 1:
				CreateUDN(G);
				cout<<"【无向网邻接矩阵】\n";
				PrintAM(G,1);
				break;
			case 2:
				CreateDN(G);
				cout<<"【有向网邻接矩阵】\n";
				PrintAM(G,1);
				break;
			case 3:
				CreateUDG(G);
				cout<<"【无向图邻接矩阵】\n";
				PrintAM(G,0);
				break;
			case 4:
				CreateDG(G);
				cout<<"【有向图邻接矩阵】\n";
				PrintAM(G,0);
				break;
			case 5:
				DFSTraverse(G);
				break;
			case 6:
				BFSTraverse(G);
				break;
			case 0:
				return 0;
			default:
				cout<<"输入错误！\n";
		}
	}
	return 0;
}

