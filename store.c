#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"


//初始化
void init_system(System *system) {
    system->product_head=NULL;

    for(int i=0;i<MAX_CARTS;i++){
        system->carts[i].id[0]='\0';
        system->carts[i].active=0;
        system->carts[i].item_head=NULL;
        system->carts[i].item_tail=NULL;
    }

    system->promotion.active=0;
    system->next_batch_id=1;
    system->revenue=0;
    system->cogs=0;
    system->gift_cost=0;

}

//free
void free_system(System *system){
    for(int i=0;i<MAX_CARTS;i++){
        CartItem *item=system->carts[i].item_head;
        while(item!=NULL){
            CartItem*temp=item;
            item=item->next;
            free(temp);
        }
        system->carts[i].item_head=NULL;
        system->carts[i].item_tail=NULL;
        system->carts[i].active=0;
    }

    Product *product = system->product_head;
    while(product!=NULL){
       Product *next_product=product->next;
       Batch*batch=product->batch_head;
       while (batch!=NULL) {
            Batch *next_batch=batch->next;
            free(batch);
            batch=next_batch;
        }
        free(product);
        product = next_product;
    }
    system->product_head=NULL;
}

Product *find_product(System*system,const char *product_id){
    Product*current=system->product_head;

    while(current!=NULL){
         if(strcmp(current->id,product_id)==0) {
            return current;
        }
        current=current->next;
    }
    return NULL;
}

int import_stock(System *system,const char *filename,int *imported_count){
    FILE*fp=fopen(filename,"r");
    if(fp==NULL) return 1;

    char line[130];
    *imported_count=0;
    while (fgets(line,sizeof(line),fp)!=NULL){
        // \n
        line[strcspn(line,"\r\n")]='\0';

        //#@&
        char *sep1=strstr(line,"###");
        char *sep2=strstr(line,"@@@");
        char *sep3=strstr(line,"&&&");
        *sep1='\0'; *sep2='\0';*sep3='\0';

        char *product_id=line;
        char *name =sep1+3;
        char *quant=sep2+3;
        char *cost=sep3+3;
        int quantity=atoi(quant);
        int unit_cost=atoi(cost);

        //product
        Product *product=find_product(system, product_id);

        if(product==NULL){
            product=malloc(sizeof(Product));

            if(product==NULL){
                fclose(fp);
                return -1;
            }

            strcpy(product->id,product_id);
            strcpy(product->name,name);
            product->price=-1; //non set price
            product->batch_head=NULL;
            product->batch_tail=NULL;
            product->next=NULL;

            if(system->product_head==NULL) {
                system->product_head=product;
            }else {
                Product *current=system->product_head;
                while(current->next != NULL) {
                    current = current->next;
                }
                current->next = product;
            }
        }

        //batch
        Batch *batch=malloc(sizeof(Batch));
        if(batch==NULL){
            fclose(fp);
            return -1;
        }
        batch->batch_id=system->next_batch_id;
        batch->quantity=quantity;
        batch->unit_cost=unit_cost;
        batch->next=NULL;
        system->next_batch_id++;

        if(product->batch_head==NULL){
            product->batch_head=batch;
            product->batch_tail=batch;
        }else{
            product->batch_tail->next=batch;
            product->batch_tail=batch;
        }
        (*imported_count)++;
    }
    fclose(fp);
    return 0;
}

//setprice
int setprice(System *system, const char *product_id, int price){
    Product *product =find_product(system,product_id);
    if(product==NULL) return -1;
    product->price=price;
    return 0;
}

int query_system(System *system, const char *product_id){
    Product*product=find_product(system,product_id);
    if(product==NULL) return -1;
    int stock=0;
    Batch*batch=product->batch_head;
    while (batch!=NULL){
        stock+=batch->quantity;
        batch=batch->next;
    }


    //print price
    if(product->price=-1){
        printf("QUERY %s %s price=none stock=%d\n",product->id,product->name,stock);
    }else{
        printf("QUERY %s %s price=%d stock=%d\n",product->id, product->name,product->price,stock);
    }

    batch=product->batch_head;
    while(batch!=NULL){
        printf("  #%d qty=%d cost=%d\n",batch->batch_id,batch->quantity,batch->unit_cost);
        batch=batch->next;
    }
    return 0;
}

void report_system(System *system){
    Product*products[MAX_PRODUCTS];
    int count=0;

    Product*product=system->product_head;
    while (product!=NULL){
        int stock=0;
        Batch*batch=product->batch_head;
        while (batch!=NULL){
            stock+=batch->quantity;
            batch=batch->next;
        }
        if (stock > 0) {
            products[count]=product;
            count++;
        }
        product=product->next;
    }
    for(int i = 0; i < count - 1; i++){
        int min=i;
        for (int j = i + 1; j < count; j++) {
            if(strcmp(products[j]->id,products[min]->id)<0)min=j;
        }
        if(min!=i){
            Product*temp=products[i];
            products[i]=products[min];
            products[min]=temp;
        }
    }
    //output
    printf("REPORT\n");
    for(int i=0;i<count;i++){
        product=products[i];
        int stock=0,value=0;

        Batch *batch = product->batch_head;
        while (batch!=NULL) {
            stock+=batch->quantity;
            value+=batch->quantity * batch->unit_cost;
            batch=batch->next;
        }
        printf("  %s stock=%d value=%d\n",product->id, stock, value);
    }

    //profit
    int profit=system->revenue-system->cogs-system->gift_cost;

    printf("REVENUE %d\n", system->revenue);
    printf("COGS %d\n", system->cogs);
    printf("GIFTCOST %d\n", system->gift_cost);
    printf("PROFIT %d\n", profit);
}