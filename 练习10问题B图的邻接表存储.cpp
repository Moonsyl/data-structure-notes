#include <iostream>
using namespace std;
#define MVNum 100
#define OK 1
#define ERROR -1
typedef int Status;
typedef char vertexType;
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
	int vexnum,arcnum;
}ALGraph;
Status CreateGraph(ALGraph &G){
	int flag;
	char v1,v2; 
	cin>>G.vexnum>>G.arcnum;
	cin>>flag;
	for(int i=0;i<G.vexnum;i++){
		cin>>G.vertices[i].data;
		G.vertices[i].firstarc=NULL;
	}
	for(int k=0;k<G.arcnum;k++){
		int i,j;
		cin>>i>>j;
		ArcNode *p1=new ArcNode;
		p1->adjvex=j;
		p1->nextarc=G.vertices[i].firstarc;
		G.vertices[i].firstarc=p1;
		if(flag==0){
		ArcNode *p2=new ArcNode;
		p2->adjvex=i;
		p2->nextarc=G.vertices[j].firstarc;
		G.vertices[j].firstarc=p2;
		}
	}
	return OK;
}
void PrintGraph(ALGraph G){
	for(int i=0;i<G.vexnum;i++){
		cout << G.vertices[i].data;
		ArcNode *p = G.vertices[i].firstarc;
		while(p){
			cout << G.vertices[p->adjvex].data;
			p = p->nextarc;
		}
		cout << endl;
	}
}
int main(){
	ALGraph G;
	CreateGraph(G);
	PrintGraph(G);
	return 0;
}

