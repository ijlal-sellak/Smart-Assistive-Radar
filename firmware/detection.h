#pragma once
const char* level(float d){return d<0?"inconnu":d<50?"danger":d<100?"avertissement":d<=200?"attention":"libre";}
int closest(float *d){int k=-1;for(int i=0;i<3;i++)if(d[i]>=0&&(k<0||d[i]<d[k]))k=i;return k;}
