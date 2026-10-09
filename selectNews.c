#include<stdio.h>
#include<stdlib.h>
#include<fcntl.h>
#include<unistd.h>
#include<sys/stat.h>
#include<sys/types.h>
#include<sys/mman.h>
#include<string.h>
#include<regex.h>

int main(){
	int fd=open("url.html",O_RDWR);
	int fsize=lseek(fd,0,SEEK_END);
	char* mmap_ptr=NULL;
	char* copy_ptr=NULL;
	copy_ptr=mmap_ptr;
	mmap_ptr=mmap(NULL,fsize,PROT_READ|PROT_WRITE,MAP_PRIVATE,fd,0);
	close(fd);

	regex_t reg;
	char* regstr="<a [^>]*href=\"\\([^\"]\\+\\?\\)\"[^>]*>\\([^<]\\+\\?\\)</a>";
	int regnum=3;
	regmatch_t match[regnum];
	regcomp(&reg,regstr,0);
	char newsName[1024];
	char newsAddr[1024];
	while(regexec(&reg,mmap_ptr,regnum,match,0)==0){
		bzero(newsName,sizeof(newsName));
		bzero(newsAddr,sizeof(newsAddr));
		snprintf(newsAddr,match[1].rm_eo-match[1].rm_so+1,"%s",mmap_ptr+match[1].rm_so);
		snprintf(newsName,match[2].rm_eo-match[2].rm_so+1,"%s",mmap_ptr+match[2].rm_so);
		mmap_ptr+=match[0].rm_eo;
		printf("新闻标题：%s\t地址：%s\n",newsName,newsAddr);
	}
	regfree(&reg);
	munmap(copy_ptr,fsize);
	printf("done!");
	return 0;
}

