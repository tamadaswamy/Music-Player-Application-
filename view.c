#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include"head.h"
void view(FILE *fp1,char *tags[],int size)
{
    char *full_tag[]={"Title","Artist Name","Album","Year","Type of Music","Comments"};
    if(fp1==NULL)
    {
        printf("The file doesn't found\n");
        return;
    }
    fseek(fp1,10,SEEK_CUR);
    for(int i=0;i<size;i++)
    {
        
        char tag1[10];
        fread(tag1,1,4,fp1);
        tag1[4]='\0';
        int size1;
        fread(&size1,1,4,fp1);
        int size2=swap(size1);       //----converting big endian to littel endian
        fseek(fp1,2,SEEK_CUR);
        char *tag_contant=malloc(size2+1);
        fread(tag_contant,1,size2,fp1);
        tag_contant[size2]='\0';
        printf(ORANGE"%s:"ORANGE,full_tag[i]);
        printf(VIOLET"%s\n"ORANGE,tag_contant+1);
        free(tag_contant);
    }
    fclose(fp1);
}
int swap(unsigned int size)
{
    unsigned char *ptr=(unsigned char*)&size;
    int s=sizeof(int);
    for(int i=0;i<s/2;i++)
    {
        char temp=ptr[i];
        ptr[i]=ptr[s-i-1];
        ptr[s-i-1]=temp;
    }
    return size;
}