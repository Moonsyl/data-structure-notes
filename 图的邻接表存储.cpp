#include <iostream>
using namespace std;
#define MVNum 100
#define OK 1
#define ERROR -1

typedef int Status;
typedef char vertexType;//表示顶点 
typedef int ArcType;//表示边 
// 边结点结构体 ArcNode
//邻接表里，每条边对应一个ArcNode节点，组成链表
typedef struct ArcNode{
	int adjvex;
	// adjvex:邻接点的下标，记录这条边连到哪个顶点（vertices数组下标）
	struct ArcNode *nextarc;
	//// nextarc:指针，指向依附同一个顶点的下一条边（链表后继）
}ArcNode;
//顶点结点结构体 VNode
typedef struct VNode{
	vertexType data;//顶点本身的数据，比如'A'
	ArcNode *firstarc;//边链表头指针，指向这个顶点的第一条边
}VNode,AdjList[MVNum];
// 就是 AdjList 是一个可以存最多100个VNode的数组类型
//邻接表图的总结构体 ALGraph
typedef struct{
	AdjList vertices;//顶点数组，整个邻接表的主体
	int vexnum,arcnum;
	// vexnum：图当前实际顶点数；arcnum：图当前实际边数
}ALGraph;

Status LocateVex(ALGraph G, char ch){
	for(int i=0;i<G.vexnum;i++){
		if(G.vertices[i].data == ch)
			return i;
	}
	return ERROR;
}

Status CreateUDG(ALGraph &G){
	char v1,v2;
	cin>>G.vexnum>>G.arcnum;
	for(int i=0;i<G.vexnum;i++){
		cin>>G.vertices[i].data;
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

void PrintGraph(ALGraph G){
	for(int i=0;i<G.vexnum;i++){
		cout << G.vertices[i].data << " : ";
		ArcNode *p = G.vertices[i].firstarc;
		while(p){
			cout << G.vertices[p->adjvex].data << " ";
			p = p->nextarc;
		}
		cout << endl;
	}
}

int main(){
	ALGraph G;
	CreateUDG(G);
	PrintGraph(G);
	return 0;
}

