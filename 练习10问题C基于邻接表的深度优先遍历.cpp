#include <iostream>
using namespace std;
#define MVNum 100
#define OK 1
#define ERROR -1
#define MaxSize 100
typedef int QElemType;
typedef int Status;
typedef int vertexType;
typedef int ArcType;
typedef struct{
    QElemType data[MaxSize];
    int front,rear;
}SqQueue;

Status InitQueue(SqQueue &Q){
    Q.front = Q.rear = 0;
    return OK;
}
bool QueueEmpty(SqQueue Q){
    return Q.front == Q.rear;
}
Status EnQueue(SqQueue &Q, QElemType e){
    if((Q.rear+1)%MaxSize == Q.front) return ERROR;
    Q.data[Q.rear] = e;
    Q.rear = (Q.rear+1)%MaxSize;
    return OK;
}
Status DeQueue(SqQueue &Q, QElemType &e){
    if(QueueEmpty(Q)) return ERROR;
    e = Q.data[Q.front];
    Q.front = (Q.front+1)%MaxSize;
    return OK;
}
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
bool visited[MVNum];
Status LocateVex(ALGraph G, vertexType ch){
	for(int i=1;i<=G.vexnum;i++){
		if(G.vertices[i].data == ch)
			return i;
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
void DFS_AL(ALGraph G,int v){
	cout<<G.vertices[v].data<<" ";
	visited[v]=true;
	ArcNode *p=G.vertices[v].firstarc;
	int w;
	while(p){
		w=p->adjvex;
		if(!visited[w]) DFS_AL(G,w);
		p=p->nextarc;
	}
}
void DFSTraverse(ALGraph G){
	for(int i=1;i<=G.vexnum;i++){
		visited[i] = false;
	}
	for(int i=1;i<=G.vexnum;i++){
		if(!visited[i]){
			DFS_AL(G,i);
		}
	}
	cout<<endl;
}
int FirstAdjVex(ALGraph G, int u){
    if(G.vertices[u].firstarc == NULL) return -1;
    return G.vertices[u].firstarc->adjvex;
}
int NextAdjVex(ALGraph G, int u, int w){
    ArcNode *p = G.vertices[u].firstarc;
    while(p != NULL && p->adjvex != w){
        p = p->nextarc;
    }
    if(p == NULL || p->nextarc == NULL) return -1;
    return p->nextarc->adjvex;
}
void BFS(ALGraph G,int v){
	SqQueue Q;
	int u,w;
	cout<<G.vertices[v].data<<" ";
	visited[v]=true;
	InitQueue(Q);
	EnQueue(Q,v);
	while(!QueueEmpty(Q)){
		DeQueue(Q,u);
		for(w=FirstAdjVex(G,u);w>=0;w=NextAdjVex(G,u,w)){
			if(!visited[w]){
				cout<<w<<" ";
				visited[w]=true;
				EnQueue(Q,w);
			}
		}
	}
}
void BFSTraverse(ALGraph G){
	for(int i=1;i<=G.vexnum;i++){
		visited[i] = false;
	}
	for(int i=1;i<=G.vexnum;i++){
		if(!visited[i]){
			BFS(G,i);
		}
	}
	cout<<endl;
}
int main(){
	ALGraph G;
	CreateUDG(G);
	DFSTraverse(G);
	BFSTraverse(G);
	return 0;
}

