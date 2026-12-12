/* Independent verifier: min pairwise Kendall tau distance, plus sanity checks.
   Input: one permutation per line, symbols separated by spaces (any consistent symbol set of size n<=16). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXN 16
int main(int argc,char**argv){
  FILE*f=fopen(argv[1],"r"); if(!f){perror("open");return 2;}
  static char line[4096]; int cap=1<<16,m=0,n=-1; int(*P)[MAXN]=malloc(sizeof(int[MAXN])*cap);
  while(fgets(line,sizeof line,f)){
    if(line[0]=='#'||line[0]=='\n') continue;
    int k=0; char*t=strtok(line," ,\t\r\n");
    while(t){ if(k>=MAXN){fprintf(stderr,"too long\n");return 2;} P[m][k++]=atoi(t); t=strtok(NULL," ,\t\r\n"); }
    if(k==0) continue;
    if(n<0) n=k; else if(k!=n){fprintf(stderr,"length mismatch line %d\n",m+1);return 2;}
    if(++m==cap){cap*=2;P=realloc(P,sizeof(int[MAXN])*cap);}
  }
  /* each row must be a permutation of the same symbol set (taken from row 0) */
  int lo=1<<30,hi=-(1<<30); for(int j=0;j<n;j++){ if(P[0][j]<lo)lo=P[0][j]; if(P[0][j]>hi)hi=P[0][j]; }
  if(hi-lo!=n-1){fprintf(stderr,"symbols not consecutive\n");return 2;}
  int(*POS)[MAXN]=malloc(sizeof(int[MAXN])*m);
  for(int i=0;i<m;i++){ int seen[MAXN]={0};
    for(int j=0;j<n;j++){ int s=P[i][j]-lo; if(s<0||s>=n||seen[s]){fprintf(stderr,"row %d not a permutation\n",i+1);return 2;} seen[s]=1; POS[i][s]=j; } }
  int md=1<<30; long pairs=0;
  for(int a=0;a<m;a++) for(int b=a+1;b<m;b++){
    int d=0; for(int x=0;x<n;x++) for(int y=x+1;y<n;y++)
      if( (POS[a][x]<POS[a][y]) != (POS[b][x]<POS[b][y]) ) d++;
    if(d==0){fprintf(stderr,"duplicate rows %d %d\n",a+1,b+1);return 2;}
    if(d<md) md=d; pairs++; }
  printf("%-22s n=%d size=%d pairs=%ld min_Kendall_distance=%d\n",strrchr(argv[1],'/')?strrchr(argv[1],'/')+1:argv[1],n,m,pairs,md);
  return 0; }
