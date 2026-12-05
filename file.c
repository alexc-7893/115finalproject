#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

static int compareproduct(const void *a, const void *b) {
    const Product *product_a=*(const Product**)a;
    const Product *product_b=*(const Product**)b;

    return strcmp(product_a->id,product_b->id);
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

int save(System *system, const char *filename){
    FILE*fp=fopen(filename,"w");
    if (fp == NULL)return -1;
    Product*products[MAX_PRODUCTS];
    int product_count=0,batch_count=0;
    
    //allproducts
    Product *product=system->product_head;
    while (product!=NULL) {
        products[product_count]=product;
        product_count++;
        Batch *batch=product->batch_head;
        while (batch!=NULL) {
            if (batch->quantity>0) {
                batch_count++;
            }
            batch=batch->next;
        }
        product=product->next;
    }
    qsort(products,product_count,sizeof(Product*),compareproduct);

    //output
    fprintf(fp,"NEXT_BATCH %d\n",system->next_batch_id);
    fprintf(fp,"PRODUCTS %d\n",product_count);
    for (int i = 0; i < product_count; i++) {
        fprintf(fp, "%s %d\n",products[i]->id,products[i]->price);
        fprintf(fp, "%s\n", products[i]->name);
    }
    if(system->promotion.active){
        fprintf(fp, "PROMO 1\n");
        fprintf(fp,"%s %d %s %d\n",system->promotion.product_a,system->promotion.min_quantity,system->promotion.product_b,system->promotion.discount);
    }else {
        fprintf(fp, "PROMO 0\n");
    }
    fprintf(fp, "TOTALS %d %d %d\n",system->revenue,system->cogs,system->gift_cost);
    fprintf(fp, "BATCHES %d\n", batch_count);
    
    for (int i = 0; i < product_count; i++) {
        Batch *batch=products[i]->batch_head;
        while(batch!=NULL){
            if (batch->quantity>0) {
                fprintf(fp, "%s %d %d %d\n",products[i]->id,batch->batch_id,batch->quantity,batch->unit_cost);
            }
            batch=batch->next;
        }
    }
    if(fclose(fp)!=0) return -1;
    return 0;
}