#include <iostream>
using namespace std;
#define MaxInt 32767
#define MVNum 100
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
int LocateVex(AMGraph G,vertexType v){
	for(int i=0;i<G.vexnum;i++){
		if(G.vexs[i]==v)
		   return i;
	}
	return ERROR;
} 
Status CreateUDN(AMGraph &G){
	cin>>G.vexnum>>G.arcnum;
	for(int i=0;i<G.vexnum;i++){
		cin>>G.vexs[i];
	}
	for(int i=0;i<G.vexnum;i++){
		for(int j=0;j<G.vexnum;j++){
			G.arcs[i][j]=MaxInt;
		}
	}
	vertexType v1,v2;
	int w;
	for(int k=0;k<G.arcnum;k++){
		cin>>v1>>v2>>w;
		int i=LocateVex(G,v1);
		int j=LocateVex(G,v2);
		if(i==ERROR||j==ERROR) return ERROR;
		G.arcs[i][j]=w;
		G.arcs[j][i]=G.arcs[i][j];
	}
	return OK;
}
Status CreateDN(AMGraph &G){
	cin>>G.vexnum>>G.arcnum;
	for(int i=0;i<G.vexnum;i++){
		cin>>G.vexs[i];
	}
	for(int i=0;i<G.vexnum;i++){
		for(int j=0;j<G.vexnum;j++){
			G.arcs[i][j]=MaxInt;
		}
	}
	vertexType v1,v2;
	int w;
	for(int k=0;k<G.arcnum;k++){
		cin>>v1>>v2>>w;
		int i=LocateVex(G,v1);
		int j=LocateVex(G,v2);
		if(i==ERROR||j==ERROR) return ERROR;
		G.arcs[i][j]=w;
	}
	return OK;
}
Status CreateUDG(AMGraph &G){
	cin>>G.vexnum>>G.arcnum;
	for(int i=0;i<G.vexnum;i++){
		cin>>G.vexs[i];
	} 
	for(int i=0;i<G.vexnum;i++){
		for(int j=0;j<G.vexnum;j++){
			G.arcs[i][j]=0;
		}
	}
	vertexType v1,v2;
	for(int k=0;k<G.vexnum;k++){
		cin>>v1>>v2;
		int i=LocateVex(G,v1);
		int j=LocateVex(G,v2);
		if(i==ERROR||j==ERROR) return ERROR;
		G.arcs[i][j]=1;
		G.arcs[j][i]=G.arcs[i][j];
	}
	return OK;
}
Status CreateDG(AMGraph &G){
	cin>>G.vexnum>>G.arcnum;
	for(int i=0;i<G.vexnum;i++){
		cin>>G.vexs[i];
	}
	for(int i=0;i<G.vexnum;i++){
		for(int j=0;j<G.vexnum;j++){
			G.arcs[i][j]=0;
		}
	}
	vertexType v1,v2;
	for(int k=0;k<G.vexnum;k++){
		cin>>v1>>v2;
		int i=LocateVex(G,v1);
		int j=LocateVex(G,v2);
		if(i==ERROR||j==ERROR) return ERROR;
		G.arcs[i][j]=1;
	}
	return OK;
}
void PrintAM(AMGraph G,int flag){
	for(int i=0;i<G.vexnum;i++){
		for(int j=0;j<G.vexnum;j++){
			if(flag == 1 &&G.arcs[i][j]==MaxInt){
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
	int choose;
	cout<<"=====邻接矩阵创建图=====\n";
	cout<<"1. 创建无向网UDN\n";
	cout<<"2. 创建有向网DN\n";
	cout<<"3. 创建无向图UDG\n";
	cout<<"4. 创建有向图DG\n";
	cout<<"请输入选择：";
	cin>>choose;
	switch(choose){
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
		default:
			cout<<"输入错误！\n";
	}
	return 0;
}
