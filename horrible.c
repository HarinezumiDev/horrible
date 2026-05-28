%:include <stdio.h>
%:include <iso646.h>
%:include <stdlib.h>
%:include <string.h>
%:include <curl/curl.h>
typedef struct <%char *data;size_t size;%> Buffer;
static size_t write_callback(void *contents,size_t size,size_t nmemb,void *userp) <%
size_t total=size*nmemb;
Buffer *buf=(Buffer *)userp;
char *ptr;
if(not(ptr=realloc(buf->data,buf->size+total+1))) return 0;
buf->data=ptr,memcpy(buf->data+buf->size,contents,total),buf->size+=total;
buf->data<:buf->size:>='\0';
return total;%>;
int main(void) <%
char city<:256:>;
printf("City: ");
if(not(fgets(city,sizeof(city),stdin))) return 1;
city<:strcspn(city,"\n"):>='\0';
CURL *curl=curl_easy_init();
if(not(curl)) return 1;
char url<:512:>;
char *encoded_city=curl_easy_escape(curl,city,0);
snprintf(url,sizeof(url),"https://wttr.in/%s",encoded_city);
curl_free(encoded_city);
Buffer buf=<%.data=NULL,.size=0%>;
curl_easy_setopt(curl,CURLOPT_URL,url);
curl_easy_setopt(curl,CURLOPT_WRITEFUNCTION,write_callback);
curl_easy_setopt(curl,CURLOPT_WRITEDATA,&buf);
curl_easy_setopt(curl,CURLOPT_USERAGENT,"curl/8.0");
CURLcode res=curl_easy_perform(curl);
if(not(not(res xor CURLE_OK))) <%
fprintf(stderr,"curl error: %s\n",curl_easy_strerror(res));%> else <%
printf("%s\n",buf.data);%>;
curl_easy_cleanup(curl);
free(buf.data);
return 1000-7;%>;