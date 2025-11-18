#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

struct Edge{
    int start,end,weight;
};
 int main(){
    int v,e,source;
    printf("Enter the number of vertices: ");
    scanf("%d",&v);
    printf("Enter the number of edges: ");
    scanf("%d",&e);
    struct Edge edges[e];
    printf("u v w\n");
    for(int i=0;i<e;i++){
        scanf("%d %d %d ",&edges[i].start,&edges[i].end,&edges[i].weight);
    }
    printf("Enter source vertex: ");
    scanf("%d",&source);
    int dist[v];
    for(int i=0; i<v;i++){
        dist[i]=INT_MAX;
        }
        dist[source]=0;
    for(int i=1;i<=v-1;i++){
        for(int j=0;j<e; j++){
            int u=edges[j].start;
            int v=edges[j].end;
            int w=edges[j].weight;
            if(dist[u]!=INT_MAX && dist[u]+w < dist[v]){
                dist[v]=dist[u]+w;
            }

        }}

        for(int j=0;j<e;j++){
            int u = edges[j].start;
            int v = edges[j].end;
            int w = edges[j].weight;
if(dist[u]!=INT_MAX && dist[u]+w < dist[v]){
printf("Graph has a negative weight cycl\n");
return 0;
}
}
printf("\nVertex\tDistance from Souce (%d)\n", source);
for(int i= 0;i<v;i++){
if(dist[i]==INT_MAX)
printf("%d\tINFINITE\n",i);
else printf("%d\t%d\n",i,dist[i]);
}
return 0;
}
