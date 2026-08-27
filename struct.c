#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct
{
	char nom[20],prenom[20] ;
	char fullname[50] ;
	int age;
}id;

id *creer(id *etd , int nb)
{
	etd = malloc(nb*sizeof(id)) ;
	if( etd == NULL )
	{
		printf("erreur d'allocation !\n");
		exit (0) ;
	}

	return etd ;
}

void liberer(void *p)
{
	free(p);
}

void remplir(id *etd,int nb)
{
	for ( int i=0 ; i<nb ; i++ )
	{
		printf("=====etudiant n° %d=====\n",i+1);
		printf("nom:");
		scanf("%s",etd[i].nom);
		printf("prenom:");
		scanf("%s",etd[i].prenom);
		printf("age:");
		scanf("%d",&etd[i].age);
		sprintf(etd[i].fullname , "%s %s",etd[i].nom , etd[i].prenom );
	}
}

void tri_nom(id *etd,int nb)
{
	id tmp;
	for (int i=0 ; i<nb-1 ; i++ )
	{
		for(int j=i+1 ; j<nb ; j++ )
		{
			if(strcmp(etd[i].fullname,etd[j].fullname) > 0)
			{
				tmp = etd[i] ;
				etd[i] = etd[j] ;
				etd[j] = tmp ;
			}
		}
	}
}

void tri_age(id *etd , int nb )
{
	id tmp;
	for (int i=0 ; i<nb-1 ; i++ )
	{
		for(int j=i+1 ; j<nb ; j++ )
		{
			if(etd[i].age > etd[j].age)
			{
				tmp = etd[i] ;
				etd[i] = etd[j] ;
				etd[j] = tmp ;
			}
		}
	}
}

void ecrire(const char *fichier,id *etd,int nb)
{
	FILE *file = fopen(fichier,"w");

	if(file == NULL )
	{
		printf("erreur d'ouverture du fichier!\n");
		exit (0);
	}

	fprintf(file,"nom\tprenom\tage\n");
	for (int i=0 ; i<nb ; i++ )
	{
		fprintf(file,"%s\t%s\t%d\n",etd[i].nom,etd[i].prenom,etd[i].age);
	}
	fclose(file);
}

void afficher(id *etd,int nb)
{
	for(int i=0 ; i<nb ; i++)
	{
		printf("%s\t%s\t%d\n",etd[i].nom,etd[i].prenom,etd[i].age);
	}
}

void recup_file(const char *fichier,id *etd,int nb)
{
	int i=0 ;
	FILE *file = fopen(fichier,"r");
	if(file == NULL )
	{
		printf("erreur d'ouverture du fichier!\n");
		exit(0);
	}
	while ( fscanf(file,"%s\t%s\t%d\n",etd[i].nom,etd[i].prenom,&etd[i].age) != EOF )
	{
		i++ ;
	}
	fclose(file);
}

void faire(const char *ordre,const char *fichier,id *etd,int nb)
{
	if(strcmp(ordre,"remplir") == 0)
	{
		remplir(etd,nb);
		afficher(etd,nb);
		ecrire(fichier,etd,nb);
	}
	else if(strcmp(ordre,"tri_nom") == 0 )
	{
		recup_file(fichier,etd,nb);
		tri_nom(etd,nb);
		afficher(etd,nb);
	}
	else if(strcmp(ordre,"tri_age") == 0 )
	{
		recup_file(fichier,etd,nb);
		tri_age(etd,nb);
		afficher(etd,nb);
	}
}


int main(int argc , char *argv[])
{
	int nb = atoi(*(argv+2));
	id *etd;
	etd = creer(etd,nb);

	faire(*(argv+1),"liste.txt",etd,nb);

	liberer(etd);

	return 0;
}

