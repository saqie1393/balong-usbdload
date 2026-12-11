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

#include "patcher.h"


//#######################################################################################################
int main(int argc, char* argv[]) {
  
FILE* in;
FILE* out;
uint8_t* buf;
uint32_t fsize;
int opt;
const char *outfilename = NULL;
int oflag=0,bflag=0;
uint32_t res;


// Parse command-line options

while ((opt = getopt(argc, argv, "o:bh")) != -1) {
  switch (opt) {
   case 'h': 
     
printf("\n Automatic Balong V7 loader patcher\n\n\
%s [options] <USB loader file>\n\n\
 Options:\n\n\
-o file  - output file. By default, only check whether patching is possible\n\
-b       - also disable the bad-block check\n\
\n",argv[0]);
    return 0;

   case 'o':
    outfilename = optarg;
    oflag=1;
    break;

   case 'b':
     bflag=1;
     break;
     
   case '?':
   case ':':  
     return 1;
    
  }
}  

printf("\n Automatic Balong V7 loader patcher, (c) forth32");

 if (optind>=argc) {
    printf("\n - No input file specified\n - Use -h for help\n");
    return 1;
}  
    
in=fopen(argv[optind],"rb");
if (in == 0) {
  printf("\n Could not open file %s",argv[optind]);
  return 1;
}

// Determine the file size
fseek(in,0,SEEK_END);
fsize=ftell(in);
rewind(in);

// Allocate a buffer and read the entire file
buf=malloc(fsize);
fread(buf,1,fsize,in);
fclose(in);

//==================================================================================

res=pv7r1(buf, fsize);
if (res != 0)  {
  printf("\n* Found signature for V7R1 at offset %08x",res);
  goto endpatch;
}  

res=pv7r2(buf, fsize);
if (res != 0)  {
  printf("\n* Found signature for V7R2 at offset %08x",res);
  goto endpatch;
}  

res=pv7r11(buf, fsize);
if (res != 0)  {
  printf("\n* Found signature for V7R11 at offset %08x",res);
  goto endpatch;
}   

res=pv7r22(buf, fsize);
if (res != 0)  {
  printf("\n* Found signature for V7R22 at offset %08x",res);
  goto endpatch;
}  

res=pv7r22_2(buf, fsize);
if (res != 0)  {
  printf("\n* Found signature for V7R22_2 at offset %08x",res);
  goto endpatch;
}

res=pv7r22_3(buf, fsize);
if (res != 0)  {
  printf("\n* Found signature for V7R22_3 at offset %08x",res);
  goto endpatch;
}

printf("\n! Erase-all patch signature not found");

//==================================================================================
endpatch:

if (bflag) {
   res=perasebad(buf, fsize);
   if (res != 0) printf("\n* Found isbad signature at offset %08x",res);
   else  printf("\n! isbad signature not found");
}

if (oflag) {
  out=fopen(outfilename,"wb");
  if (out != 0) {
    fwrite(buf,1,fsize,out);
    fclose(out);
  }
  else printf("\n Could not open output file %s",outfilename);
}
free(buf);
printf("\n");
return 0;
}

   