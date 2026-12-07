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
    system->promotion.product_a[0]='\0';
    system->promotion.product_b[0]='\0';
    system->promotion.min_quantity=0;
    system->promotion.discount=0;    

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
        system->carts[i].id[0]='\0';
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
    
    system->promotion.active=0;
    system->promotion.product_a[0]='\0';
    system->promotion.product_b[0]='\0';
    system->promotion.min_quantity=0;
    system->promotion.discount=0;    

    system->next_batch_id=1;
    system->revenue=0;
    system->cogs=0;
    system->gift_cost=0;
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
    if(product->price==-1){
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

//promotion
int set_promotion(System *system,const char *product1,int min,const char *product2,int discount_percent){

    if (find_product(system, product1)==NULL || find_product(system, product2)==NULL)return -1;

    strcpy(system->promotion.product_a,product1);
    system->promotion.min_quantity = min;
    strcpy(system->promotion.product_b, product2);
    system->promotion.discount=discount_percent;
    system->promotion.active = 1;
    return 0;
}

//newc art
int create_cart(System*system,const char *cart_id){
    for (int i = 0; i < MAX_CARTS; i++){
        if(system->carts[i].active==0){
            strcpy(system->carts[i].id,cart_id);

            system->carts[i].item_head=NULL;
            system->carts[i].item_tail=NULL;
            system->carts[i].active = 1;
            return 0;
        }
    }
    return -1;
}

int add(System *system,const char *cart_id,const char *product_id,int quantity,int *total_quantity){

    //find cart
    Cart*cart=NULL;
    for (int i = 0; i < MAX_CARTS; i++){
        if(system->carts[i].active == 1 && strcmp(system->carts[i].id, cart_id)==0){
            cart=&system->carts[i];
            break;
        }
    }
    if (cart == NULL)return -1;

    //find product
    Product *product=find_product(system,product_id);
    if(product==NULL)return -2;
    CartItem*item=cart->item_head;
    while (item != NULL) {
        if (item->product==product) {
            if(quantity<=0 || item->quantity+quantity>1000) return -4;

            item->quantity+=quantity;
            *total_quantity=item->quantity;
            return 0;
        }
        item=item->next;
    }
    //new item in cart
    CartItem *new_item=malloc(sizeof(CartItem));
    if(new_item==NULL) return-3;
    new_item->product=product;
    new_item->quantity=quantity;
    new_item->next=NULL;

    if(cart->item_head==NULL){
        cart->item_head=new_item;
        cart->item_tail=new_item;
    }else{
        cart->item_tail->next=new_item;
        cart->item_tail=new_item;
    }
    *total_quantity=quantity;

    return 0;
}