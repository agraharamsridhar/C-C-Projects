#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define PREFIX_LEN 16


void show_ipint_to_ip(unsigned int ipint)
{
    unsigned char temp[PREFIX_LEN];
    temp[0] = ipint>>24 & 0xff;
    temp[1] = ipint>>16 & 0xff;
    temp[2] = ipint>>8 & 0xff;
    temp[3] = ipint& 0xff;
    printf("ipint %u to ip is %u:%u:%u:%u\n",ipint,temp[0],temp[1],temp[2],temp[3]);
}

unsigned int ip_to_int(char *ipadd)
{
    unsigned int result=0;
    int i,j=24;
    unsigned int short_int=0;
    for(i=0;ipadd[i];i++){
        if(ipadd[i]!='.')
        {
            short_int = short_int*10 + (ipadd[i]-'0');
        }
        else
        {
            result = result | (short_int<<j);
            printf("result is %u\n",short_int);
            short_int = 0;
            j-=8;
        }
    }
    result = result | (short_int);
    return result;
}
unsigned int get_nw_id(char *ipadd,char mask) {
    
    unsigned ip_int = ip_to_int(ipadd);
    printf("ip in int is %u\n",ip_int);
    unsigned int mask_int;
    mask_int = (0xffffffffu) << (32-mask);
    unsigned int final_result  = ip_int & mask_int;
    printf("nw_id is %lu\n",final_result);
    show_ipint_to_ip(final_result);
    return final_result;
}

unsigned int get_subnet_cardinality(char mask)
{
    unsigned int cardinality= pow(2,32-mask)- 2;
    printf("cardinalty of mask % u is %u\n",mask, cardinality);
    return cardinality;
    
}
void get_broadcast_address(char *ipadd,char mask,char *ipadd_buffer) {
    
    unsigned int nw_id = get_nw_id(ipadd, mask);
    
    unsigned int mask_int = 0;
    mask_int = 0xffffffff>>mask;
    unsigned int broadcast_int = nw_id | mask_int;
    unsigned int broadcast_string[4];
    broadcast_string[0] = broadcast_int>>24 & 0xff;
    
    broadcast_string[1] = broadcast_int>>16 & 0xff;
    broadcast_string[2] = broadcast_int>>8 & (0xff);
    broadcast_string[3] = (broadcast_int) & (0xff);
  
    snprintf(ipadd_buffer,16,"%u:%u:%u:%u",broadcast_string[0],broadcast_string[1],broadcast_string[2],broadcast_string[3]);
}
int check_ip_subnet(char *network_id,char mask,char *check_ip)
{
    
    unsigned int min_val = 0;
    unsigned int max_val = get_subnet_cardinality(mask)+1;
    printf("max value of the network is %u\n",max_val);
    unsigned int check_ip_int = ip_to_int(check_ip);
    unsigned int check_val = check_ip_int & (0xffffffff >> (mask));
    printf("value of the check_ip is %u\n",check_val);
    if(check_val > 0 && check_val < max_val)
        return 1;
    else
        return 0;
    
    
}
int main() {
    // Write C code here
    printf("Try programiz.pro");
    char ipadd_buffer[PREFIX_LEN];
    memset(ipadd_buffer,0,PREFIX_LEN);
    char *ip_add = "10.1.23.10";
    char mask = 24;
    get_subnet_cardinality(mask);
    get_broadcast_address(ip_add,mask,ipadd_buffer);
    printf("Boradcast add is %s\n",ipadd_buffer);
    char *nw_id = "192.168.0.0";
    char *check_ip = "192.168.0.13";
    if(check_ip_subnet(nw_id,mask,check_ip))
    {
        printf("%s is a subnet of %s",check_ip,nw_id);
    }
    else
    {
        printf("%s is a not a subnet of %s",check_ip,nw_id);
    }
    
    return 0;
}
