#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include"head.h"
void edit(char *filename,char *tags[],int size)
{
    printf(BLUE"Enter new_file with .mp3 extension: "RESET);
    char new_filename[20];
    scanf("%s",new_filename);
    FILE *fp1=fopen(filename,"rb");
    FILE *fp2=fopen(new_filename,"wb");
    if(fp1==NULL||fp2==NULL)
    {
        printf(RED"the file doesn't found\n"RESET);
        return;
    }
    if((strstr(new_filename,".mp3"))!=NULL)
    {
        char header[10];
        fread(header,1,10,fp1);  
        fwrite(header,1,10,fp2); //-----copied first 10bytes
        printf(YELLOW"Enter the tag to edit:\n"
               "   1.TIT2\n"
               "   2.TALB\n"
               "   3.TYER\n"
               "   4.TCON\n"
               "   5.COMM\n"
               "   6.TPE1\n"RESET );
        char edit_tag[5];       //---for tag compareation 
        printf(GREEN"Enter the tag name : "RESET);
        scanf("%s",edit_tag);
        for(int i=0;i<size;i++)
        {
            char new_tagcontant[200];  //---giving new tag information
            char tag_name[5];
            fread(tag_name,1,4,fp1);
            tag_name[4]='\0';
            int size1;
            fread(&size1,1,4,fp1);  //-------big endian
            int contant_size=swap(size1);  //---------converting bigendian to littelendian
            char flag[2];
            fread(flag,1,2,fp1);
            char *contant=malloc(contant_size+1);
            fread(contant,1,contant_size,fp1);
            contant[contant_size]='\0';
            if((strcmp(edit_tag,tag_name))==0)
            {
                
                printf(GREEN"Enter the new_contant: "RESET);
                scanf(" %[^\n]",new_tagcontant);
                int newcontant_size=strlen(new_tagcontant)+1;//------new string size
                int newcontant_size1=swap(newcontant_size);  //--------converting littel endian to bigendian
                fwrite(tag_name,1,4,fp2);
                fwrite(&newcontant_size1,1,4,fp2);
                fwrite(flag,1,2,fp2);
                fputc(0,fp2);
                fwrite(new_tagcontant,1,strlen(new_tagcontant),fp2);
                // printf(ORANGE"%s:"RESET,tag_name);
                // printf(ORANGE"%s\n"RESET,new_tagcontant);
            }
            else
            {
                
                fwrite(tag_name,1,4,fp2);
                fwrite(&size1,1,4,fp2);
                fwrite(flag,1,2,fp2);
                fwrite(contant,1,contant_size,fp2);
                // printf(ORANGE"%s:"RESET,tag_name);
                // printf(ORANGE"%s\n"RESET,contant+1); 
                
            }
            free(contant);
        }
    }
    else
    {
        printf(RED"Enter file with .mp3 extension\n"RESET);
    }
    fclose(fp1);
    fclose(fp2);
    remove(filename);
    if((rename(new_filename,filename))==0)
    {
        printf(GREEN"Successfully edited\n"RESET);
        printf(GREEN"File renamed successfully\n"RESET);
    } 
}