#include<stdio.h>
#include<string.h>
#include"head.h"
int main()
{
    char filename[20];
    printf(BLUE"Enter the filename with .mp3 extension: "RESET);
    scanf("%s",filename);
    FILE *fp1=fopen(filename,"rb");
    if(fp1==NULL)
    {
        printf(RED"file doesn.t exists\n"RESET);
        return 0;
    }
    if(strstr(filename,".mp3"))
    {
        char *tags[]={"TIT2","TALB","TYER","TCON","COMM","TPE1"};       //---------------(TAG NAMES)
        int size_tags=sizeof(tags)/sizeof(tags[0]);
        printf(GREEN"1.View mp3 tag information\n"
                    "2.Edit mp3 tag information\n"RESET);
        int option;
        printf(YELLOW"Choose your option : "RESET);
        scanf("%d",&option);
        switch(option)
        {
            case 1:
                   printf(INDIGO"VIEWING %s.mp3 FILE TAG INFORMATION\n"RESET,filename);
                   view(fp1,tags,size_tags);
                   break;
            case 2:
                   printf(INDIGO"EDITING %s.mp3 FILE TAG INFORMATION\n"RESET,filename);
                   edit(filename,tags,size_tags);
                   break;
            default:
                   printf(RED"Invalid input\n"RESET);
        }
    }
    else
    {
        printf("Enter the .mp3 extension file\n");
    }
}