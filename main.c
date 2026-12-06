#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

int main(){
    System system;
    init_system(&system);
    char command[32];

    while (scanf("%31s",command)==1){
        //IMPORT
        if(strcmp(command,"IMPORT")==0){

            char filename[128];
            int import_count;
            scanf("%127s", filename);

            int result=import_stock(&system,filename,&import_count);
            if(result==1) printf("ERR FILE_OPEN\n");
            else if (result==-1) printf("ERR MEMORY\n");
            else printf("OK IMPORT %d\n", import_count);

        //PRICE
        }else if (strcmp(command,"PRICE")==0){
            char product[ID_LEN];
            int price;
            scanf("%15s %d",product,&price);
            int result=setprice(&system,product,price);
            if(result==0) printf("OK PRICE %s %d\n",product,price);
            else printf("ERR NO_PRODUCT\n");

        //PROMO
        }else if (strcmp(command,"PROMO")==0){
            char product1[ID_LEN];
            int min;
            char product2[ID_LEN];
            int percent;
            scanf("%15s %d %15s %d",product1,&min,product2,&percent);
            int result=set_promotion(&system,product1,min,product2,percent);
            (void)result;
            if(result==0) printf("OK PROMO\n");
            else  printf("ERR NO_PRODUCT\n");

        //CART
        }else if (strcmp(command,"CART")==0){
            char cart[ID_LEN];
            scanf("%15s",cart);
            int result=create_cart(&system,cart);
            (void)result;
            if(result==0) printf("OK CART %s\n",cart);
            else printf("ERR NO_CART\n");

        //ADD
        }else if (strcmp(command,"ADD")==0){
            char cart[ID_LEN];
            char product[ID_LEN];
            int quantity,ttl;
            scanf("%15s %15s %d",cart,product,&quantity);
            int result=add(&system,cart,product,quantity,&ttl);
            (void)result;
            if(result==0) printf("OK ADD %s %s %d\n",cart,product,quantity);
            else if (result==-1) printf("ERR NO_CART\n");
            else if (result==-1) printf("ERR NO_PRODUCT\n");
            else if (result==-1) printf("ERR MEMORY\n");
            

        //CHECKOUT
        }else if (strcmp(command,"CHECKOUT")==0){
            char cart[ID_LEN];
            scanf(" %15s",cart);
            int result=checkout(&system,cart);
            (void)result;

        //QUERY
        }else if (strcmp(command,"QUERY")==0){
            char product[ID_LEN];
            scanf("%15s",product);
            int result=query_system(&system,product);
            if(result!=0) printf("ERR NO_PRODUCT\n");
        
        //REPORT
        }else if (strcmp(command,"REPORT")==0){
            report_system(&system);
        
        //SAVE
        }else if (strcmp(command,"SAVE")==0){
            char filename[128];
            scanf("%127s",filename);
            int result=save(&system,filename);
            if(result!=0) printf("ERR FILE_OPEN\n");
            else printf("OK SAVE\n");

        //LOAD
        }else if (strcmp(command,"LOAD")==0){
            char filename[128];
            scanf("%127s",filename);
            int result=load(&system,filename);
            if(result!=0) printf("ERR FILE_OPEN\n");
            else printf("OK LOAD\n");

        //QUIT
        }else if (strcmp(command,"QUIT")==0){
            printf("BYE\n");
            break;
        }
    }

    free_system(&system);
    return 0;
}