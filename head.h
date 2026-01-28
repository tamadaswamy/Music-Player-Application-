#define RED     "\x1b[31m"
#define ORANGE  "\x1b[91m"
#define YELLOW  "\x1b[33m"
#define GREEN   "\x1b[32m"
#define BLUE    "\x1b[34m"
#define INDIGO  "\x1b[35m"
#define VIOLET  "\x1b[95m"
#define RESET   "\x1b[0m"
void view(FILE *fp1,char *tags[],int size);
void edit(char *filename,char *tags[],int size1);
int swap(unsigned int size);