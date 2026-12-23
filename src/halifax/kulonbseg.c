/* Fejlesztoi eszkoz: ket JPEG egyutthatoinak kulonbsege -> C tablazat */
#include <stdio.h>
#include <stdlib.h>
#include "jpeglib.h"
static jvirt_barray_ptr *be(struct jpeg_decompress_struct*c,struct jpeg_error_mgr*e,const char*f){FILE*h=fopen(f,"rb");c->err=jpeg_std_error(e);jpeg_create_decompress(c);jpeg_stdio_src(c,h);jpeg_read_header(c,TRUE);return jpeg_read_coefficients(c);}
int main(int n,char**v){struct jpeg_decompress_struct a,b;struct jpeg_error_mgr ea,eb;jvirt_barray_ptr*pa=be(&a,&ea,v[1]),*pb=be(&b,&eb,v[2]);int db=0,blk=0;
 printf("static const short %s[] = {",v[3]);
 for(int c=0;c<3;c++){jpeg_component_info*i=&a.comp_info[c];for(int k=0;k<64;k++)if(i->quant_table->quantval[k]!=b.comp_info[c].quant_table->quantval[k]){fprintf(stderr,"kvant!\n");return 1;}
  int mx=0,my=0,x0=99999;
  for(JDIMENSION y=0;y<i->height_in_blocks;y++){JBLOCKARRAY p=a.mem->access_virt_barray((j_common_ptr)&a,pa[c],y,1,FALSE),q=b.mem->access_virt_barray((j_common_ptr)&b,pb[c],y,1,FALSE);
   for(JDIMENSION x=0;x<i->width_in_blocks;x++){int m=0;for(int k=0;k<64;k++)m+=p[0][x][k]!=q[0][x][k];if(!m)continue;blk++;if((int)x>mx)mx=x;if((int)x<x0)x0=x;my=y;printf("\n%d,%d,%d,%d",c,y,x,m);for(int k=0;k<64;k++)if(p[0][x][k]!=q[0][x][k]){printf(",%d,%d",k,q[0][x][k]-p[0][x][k]);db++;}printf(",");}}
  fprintf(stderr,"%s komp %d: x %d-%d, y max %d\n",v[3],c,x0,mx,my);}
 printf("\n-1};\n");fprintf(stderr,"blokk %d, ertek %d\n",blk,db);return 0;}
