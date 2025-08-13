#include<stdio.h>
#include<stdlib.h>
#include<math.h>

struct coordinate{
  int x, y;
};
typedef struct coordinate pos;

int main(int argc, char*argv[]){

  int L, tmax, N, i, j, k, *particles, *new_particles, nump, tmp, r2;
  unsigned int seed;
  double rho, cas, r2media;
  pos  *label;
  FILE *fdr, *ret, *fp;
  
  if(argc!=4){
    fprintf(stderr, "Riavvia %s, inserisci:\n\n1) Lunghezza bordo\n2) Densità compresa tra 0 e 1\n3) Tempo massimo.\n\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  L=atoi(argv[1]);
  rho=atof(argv[2]);
  tmax=atoi(argv[3]);

  N=L*L;

  fdr=fopen("/dev/random","r");
  if(fdr==NULL){
    fprintf(stderr,"Errore nell'apertura del file.\n");
    exit(EXIT_FAILURE);
  }
  fread(&seed,sizeof(unsigned int),1,fdr);
  srand(seed);
  fclose(fdr);
 
  label=(pos*)calloc(N,sizeof(pos));
  if(label==NULL){
    fprintf(stderr,"Errore nell'allocazione dinamica della memoria.\n");
    exit(EXIT_FAILURE);
  }

  label[0].x=0;
  label[0].y=0;
  for(i=1;i<N;i++){
    if(label[i-1].x==(L-1)){
      label[i].x=0;
      label[i].y=(label[i-1].y)+1;
    }else{
      label[i].x=(label[i-1].x)+1;
      label[i].y=label[i-1].y;
    }
  }
  
  ret=fopen("reticolo.dat","w");
  fp=fopen("dati_gas.dat","w");
  if(ret==NULL || fp==NULL){
    fprintf(stderr,"\nErrore nell'apertura del file.\n");
    exit(EXIT_FAILURE);
  }
  
  fprintf(fp,"#Tempo Distanza quadratica media\n");
  
  for(i=0;i<tmax;i++){
    
    nump=0;
    particles=(int*)calloc(N,sizeof(int));
    new_particles=(int*)calloc(N,sizeof(int));
    if(particles==NULL || new_particles==NULL){
      fprintf(stderr,"Errore nell'allocazione dinamica della memoria.\n");
      exit(EXIT_FAILURE);
    }
    
    //INIZIALE DISTRIBUZIONE DELLE PARTICELLE
    for(j=0;j<N;j++){
      cas=(double)rand()/RAND_MAX;
      if(cas<rho){
	particles[j]=j;
	new_particles[j]=j;
	nump++;
      }else{
	particles[j]=-1;
	new_particles[j]=-1;
      }
      fprintf(ret,"%d ",particles[j]);
    }
    
    fprintf(ret,"\n\n"); 

    //REDISTRIBUZIONE PARTICELLE
    for(j=0;j<N;j++){
      if(new_particles[j]>=0){
	tmp=new_particles[j];
	cas=(double)rand()/RAND_MAX;
	if(cas<0.25){ //sposto la particella in basso
	  if((j>=L*(L-1))&&(j<=L*L-1)){
	    new_particles[j]=new_particles[L-L*L+j];
	    new_particles[L-L*L+j]=tmp;
	  }else{
	    new_particles[j]=new_particles[j+L];
	    new_particles[j+L]=tmp;
	  }
	}else if(cas>=0.25 && cas<0.5){  //a destra
	  if(j==(L*L-1)){
	    new_particles[j]=new_particles[0];
	    new_particles[0]=tmp;
	  }else{
	    new_particles[j]=new_particles[j+1];
	    new_particles[j+1]=tmp;
	  }
	}else if(cas>=0.5 && cas<0.75){  //sopra
	  if((j>=0)&&(j<=L-1)){
	    new_particles[j]=new_particles[j+L*L-L];
	    new_particles[j+L*L-L]=tmp;
	  }else{
	    new_particles[j]=new_particles[j-L];
	    new_particles[j-L]=tmp;
	  }
	}else if(cas>=0.75){  //a sinistra
	  if(j==0){
	    new_particles[0]=new_particles[L*L-1];
	    new_particles[L*L-1]=tmp;
	  }else{
	    new_particles[j]=new_particles[j-1];
	    new_particles[j-1]=tmp; 
	  }
	}
      } 
    }
    r2=0;
    for(j=0;j<N;j++){
      fprintf(ret,"%d ",new_particles[j]);
      for(k=0;k<N;k++){
	if((new_particles[j]==particles[k])&&(new_particles[j]>=0)&&(particles[k]>=0)){
	  r2+=(label[j].x-label[k].x)*(label[j].x-label[k].x)+(label[j].y-label[k].y)*(label[j].y-label[k].y);
	}
      }
    }
    fprintf(ret,"\n\nFine combinazione.\n\n");
    r2media=(double)(r2/nump);
    fprintf(fp,"\n  %d         %lf", i,r2media);
    free(particles);
    free(new_particles);
  }
  
  fclose(ret);
  fclose(fp);
  free(label);

  return 0;
}
