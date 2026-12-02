#include <iostream>
using namespace std;
#define MVNum 100
#define OK 1
#define ERROR 0
typedef int Status;
typedef char vertexType;
typedef int ArcType;
typedef struct{
	vertexType vexs[MVNum];
	ArcType arcs[MVNum][MVNum];
	int vexnum,arcnum;
}AMGraph;
Status CreateGraph(AMGraph &G, int flag){
	for(int i=0;i<G.vexnum;i++){
		for(int j=0;j<G.vexnum;j++){
			G.arcs[i][j]=0;
		}
	}
	int h,k;
	for(int t=0;t<G.arcnum;t++){
		cin>>h>>k;
		G.arcs[h][k]=1;
		if(flag == 0){ 
			G.arcs[k][h]=1;
		}
	}
	return OK;
}
int main(){
	AMGraph G;
	int n,m,flag;
	cin >> n >> m;
	G.vexnum = n;
	G.arcnum = m;
	cin >> flag;
	for(int i=0;i<n;i++){
		cin >> G.vexs[i];
	}
	CreateGraph(G, flag);
	for(int i=0;i<n;i++){
		for(int j=0;j<n;j++){
			cout << G.arcs[i][j];
		}
		cout << endl;
	}
	return 0;
}

