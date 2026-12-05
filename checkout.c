#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

static void close_cart(Cart *cart){
    CartItem *item=cart->item_head;
    while (item!=NULL) {
        CartItem *next=item->next;
        free(item);
        item = next;
    }
    cart->item_head=NULL;
    cart->item_tail=NULL;
    cart->active=0;
}

static int get_stock(Product *product) {
    int stock=0;
    Batch *batch=product->batch_head;
    while (batch!=NULL) {
        stock+=batch->quantity;
        batch=batch->next;
    }
    return stock;
}

static int take_stock(Product *product, int quantity){
    int cost=0;
    while (quantity>0 && product->batch_head!=NULL) {
        Batch *batch=product->batch_head;
        int take=batch->quantity;
        if (take>quantity)take=quantity;

        //reduce quantity
        cost+=take * batch->unit_cost;
        batch->quantity-=take;
        quantity-=take;

        //release
        if (batch->quantity==0) {
            product->batch_head=batch->next;
            if(product->batch_head==NULL) {
                product->batch_tail=NULL;
            }
            free(batch);
        }
    }
    return cost;
}

static int compare(const void *a, const void *b) {
    const CartItem *item_a=*(const CartItem **)a;
    const CartItem *item_b=*(const CartItem **)b;

    return strcmp(item_a->product->id,item_b->product->id);
}

//checkout
int checkout(System *system, const char *cart_id){
    Cart *cart = NULL;
    for (int i = 0; i < MAX_CARTS; i++){
        if(system->carts[i].active == 1 && strcmp(system->carts[i].id, cart_id)==0){
            cart=&system->carts[i];
            break;
        }
    }
    if(cart==NULL) {
        printf("ERR NO_CART\n");
        return -1;
    }
    CartItem *items[MAX_PRODUCTS];
    int item_count=0;
    CartItem *item=cart->item_head;
    while(item!=NULL) {
        items[item_count]=item;
        item_count++;
        item=item->next;
    }

    qsort(items,item_count,sizeof(CartItem*),compare);

    //check
    for(int i = 0; i < item_count; i++){
        Product*product=items[i]->product;
        if(product->price==-1){
            printf("ERR NO_PRICE\n");
            close_cart(cart);
            return -2;
        }
        int stock = get_stock(product);
        if (stock < items[i]->quantity) {
            printf("ERR INSUFFICIENT %s\n", product->id);
            close_cart(cart);
            return -3;
        }
    }

    //promotion
    int havepromotion=0;
    if(system->promotion.active){
        int quantity=0;
        for (int i = 0; i < item_count; i++) {
            if (strcmp(items[i]->product->id,system->promotion.product_a)==0) {
                quantity= items[i]->quantity;
                break;
            }
        }
        if (quantity>=system->promotion.min_quantity) havepromotion=1;
    }


    //ttl amount and price
    int ttl=0;
    int totals[MAX_PRODUCTS];
    int percentages[MAX_PRODUCTS];
    int discounted[MAX_PRODUCTS];
    for (int i = 0; i < item_count; i++) {
        Product*product=items[i]->product;
        int price=product->price;
        int quantity=items[i]->quantity;

        int percent=100;
        discounted[i] = 0;
        if (havepromotion && strcmp(product->id, system->promotion.product_b)==0) {
            percent = system->promotion.discount;
            discounted[i] = 1;
        }

        percentages[i]=percent;
        totals[i]=(price*quantity*percent+50)/100;
        ttl+=totals[i];
    }

    //print receipt
    printf("RECEIPT %s\n",cart_id);
    for (int i = 0; i < item_count; i++) {
        Product*product=items[i]->product;
        printf("  %s x%d @%d",product->id,items[i]->quantity,product->price);
        if (discounted[i]) printf(" *%d%%", percentages[i]);
        printf(" = %d\n",totals[i]);
    }
    printf("TOTAL %d\n",ttl);

    //cost
    int cost = 0;
    for (int i = 0; i < item_count; i++) {
        Product*product=items[i]->product;
        cost+=take_stock(product,items[i]->quantity);
    }
    printf("COST %d\n",cost);

    //gift
    int giftcount=ttl/1000;
    int given=0;
    int giftcost=0;

    while(given<giftcount){
        Product *best=NULL;
        int lowest=0;
        for (Product *p=system->product_head;p!= NULL;p=p->next){
            if(p->price==-1 || p->batch_head==NULL) continue;

            //gift price
            int margin=p->price - p->batch_head->unit_cost;
            if (best==NULL || margin < lowest ||(margin == lowest&&strcmp(p->id, best->id) < 0)){
                best=p;
                lowest=margin;
            }
        }
        if (best==NULL)break;

        //reduce quantity
        int unit_cost=best->batch_head->unit_cost;
        printf("GIFT %s @%d\n",best->id, unit_cost);
        giftcost+=take_stock(best, 1);
        given++;
    }

    //output
    if(given==0) printf("GIFT none\n");
    if (given<giftcount) printf("GIFT_SHORT %d\n",giftcount-given);

    system->revenue+=ttl;
    system->cogs+=cost;
    system->gift_cost+=giftcost;
    int profit=ttl-cost-giftcost;
    printf("PROFIT %d\n",profit);

    close_cart(cart);
    return 0;
}