//   Replace the partition table in a USB loader
// 
// 
#include <stdio.h>
#include <stdint.h>

#ifndef WIN32
//%%%%
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#else
//%%%%
#include <windows.h>
#include "getopt.h"
#include "printf.h"
#endif

#include "parts.h"

  
//############################################################################################################3

int main(int argc, char* argv[]) {
  
  
int opt;  
int mflag=0;
const char *ptfile = NULL;
int rflag=0,xflag=0;

uint32_t ptaddr;
struct ptable_t ptable;

FILE* ldr;
FILE* out;
FILE* in;

while ((opt = getopt(argc, argv, "mr:hx")) != -1) {
  switch (opt) {
   case 'h': 
     
printf("\n USB loader partition table utility\
\n\n\
%s [options] <USB loader file>\n\n\
 Options:\n\n\
-m       - display the current partition table\n\
-x       - extract the current table to ptable.bin\n\
-r <file>- replace the table with the one in the specified file\n\
\n",argv[0]);
    return 0;
    
   case 'm':
    mflag=1;
    break;
    
   case 'x':
    xflag=1;
    break;
    
   case 'r':
     rflag=1;
     ptfile = optarg;
     break;
     
   case '?':
   case ':':  
     return 1;
  
  }  
}  
if (optind>=argc) {
    printf("\n - No loader file specified\n");
    return 1;
}  

ldr=fopen(argv[optind],"r+b");
if (ldr == 0) {
  printf("\n Could not open file %s\n",argv[optind]);
  return 1;
}

 
// Find the partition table in the loader file

ptaddr=find_ptable(ldr);
if (ptaddr == 0) {
  printf("\n Partition table not found in the loader\n");
  return 1;
}
// Read the current table
fread(&ptable,sizeof(ptable),1,ldr);

if (xflag) {
   out=fopen("ptable.bin","wb");
   fwrite(&ptable,sizeof(ptable),1,out);
   fclose(out);
}   

if (mflag) {
  show_map(ptable);
}

if (mflag | xflag) return 0;

  
if (rflag) { 
  in=fopen(ptfile,"rb");
  if (in == 0) {
    printf("\n Could not open file %s",ptfile);
    return 1;
  }
  fread(&ptable,sizeof(ptable),1,in);
  fclose(in);
  
  // Validate the file
  if (memcmp(ptable.head,headmagic,16) != 0) {
    printf("\n The input file is not a partition table\n");
    return 1;
  }
  fseek(ldr,ptaddr,SEEK_SET);
  fwrite(&ptable,sizeof(ptable),1,ldr);
  fclose(ldr);
  
}  
return 0;
}
