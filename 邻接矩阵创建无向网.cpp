#include <iostream>
using namespace std;
#define MaxInt 32767
#define MVNum  100
#define OK 1
#define ERROR -1
typedef int Status;
typedef char vertexType;
typedef int ArcType;
typedef struct{
	vertexType vexs[MVNum];
	ArcType arcs[MVNum][MVNum];
	int vexnum,arcnum;
}AMGraph;
// 查找顶点v在顶点数组中的下标，失败返回ERROR
int LocateVex(AMGraph G,vertexType v){
	for(int i=0;i<G.vexnum;i++){
		if(G.vexs[i]==v)
		   return i;
	}
	return ERROR;
}
// 创建无向网（邻接矩阵）
Status CreateUDN(AMGraph &G){
	cin>>G.vexnum>>G.arcnum;
	// 输入顶点
	for(int i=0;i<G.vexnum;i++){
		cin>>G.vexs[i];
	}
	// 邻接矩阵初始化：全部置为无穷大（无边）
	for(int i=0;i<G.vexnum;i++){
		for(int j=0;j<G.vexnum;j++){
			G.arcs[i][j]=MaxInt;
		}
	}
	vertexType v1,v2;
	int w;// 权值w
	for(int k=0;k<G.arcnum;k++){
		cin>>v1>>v2>>w;
		int i=LocateVex(G,v1);
		int j=LocateVex(G,v2);
		if(i==ERROR || j==ERROR) return ERROR;
		G.arcs[i][j]=w;
		G.arcs[j][i]=G.arcs[i][j];// 无向图，对称
	}
	return OK;
}
void PrintAM(AMGraph G){
	for(int i=0;i<G.vexnum;i++){
		for(int j=0;j<G.vexnum;j++){
			if(G.arcs[i][j]==MaxInt){
				cout<<"~\t";
			}else{
				cout<<G.arcs[i][j]<<"\t";
			}
		}
		cout<<endl;
	}
}
int main(){
	AMGraph G;
	CreateUDN(G);
	PrintAM(G);
	return 0;
	return 0;
}
