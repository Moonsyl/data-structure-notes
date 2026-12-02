#include <iostream>
using namespace std;
#define MVNum 100 //最大顶点数
#define OK 1
#define ERROR 0
typedef int Status;
typedef int vertexType;
typedef int ArcType;
typedef struct ArcNode{
	int adjvex;
	struct ArcNode *nextarc;
}ArcNode;
typedef struct VNode{
	vertexType data;
	ArcNode *firstarc;
}VNode,AdjList[MVNum];
typedef struct{
	AdjList vertices;
	int vexnum;
	int arcnum;
}ALGraph;
Status LocateVex(ALGraph G,vertexType v){
	for(int i=1;i<=G.vexnum;i++){
		if(G.vertices[i].data==v){
			return i;
		}
	}
	return ERROR;
}
Status CreateUDG(ALGraph &G){
	int v1,v2;
	cin>>G.vexnum>>G.arcnum;
	for(int i=1;i<=G.vexnum;i++){
		G.vertices[i].data=i;
		G.vertices[i].firstarc=NULL;
	}
	for(int k=0;k<G.arcnum;k++){
		cin>>v1>>v2;
		int i=LocateVex(G,v1);
		int j=LocateVex(G,v2);
		ArcNode *p1=new ArcNode;
		p1->adjvex=j;
		p1->nextarc=G.vertices[i].firstarc;
		G.vertices[i].firstarc=p1;
		ArcNode *p2=new ArcNode;
		p2->adjvex=i;
		p2->nextarc=G.vertices[j].firstarc;
		G.vertices[j].firstarc=p2;
	}
	return OK;
}
void PrintAdjList(ALGraph G){
	for(int i=1;i<=G.vexnum;i++){
		cout<<G.vertices[i].data;
		ArcNode *p=G.vertices[i].firstarc;
		while(p){
			cout<<p->adjvex;
			p=p->nextarc;
		}
		cout<<endl;
	}
}
int main(){
	ALGraph G;
	CreateUDG(G);
	PrintAdjList(G);
	return 0;
} 
