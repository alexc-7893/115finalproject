#ifndef STORE_H
#define STORE_H

//base
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//max value
#define MAX_PRODUCTS 100
#define MAX_CARTS 10

#define ID_LEN 16
#define NAME_LEN 32



//進貨批次
typedef struct Batch{
    int batch_id;
    int quantity;
    int unit_cost;
    struct Batch *next;
}Batch;

//商品
typedef struct Product{
    char id[ID_LEN];
    char name[NAME_LEN];
    int price;
    Batch *batch_head;
    Batch *batch_tail;
    struct Product *next;
}Product;

//購物車內
typedef struct CartItem{
    Product *product;
    int quantity;
    struct CartItem *next;
}CartItem;

//購物車
typedef struct Cart{
    char id[ID_LEN];
    CartItem *item_head;
    CartItem *item_tail;

    int active;
}Cart;

//促銷
typedef struct Promotion{
    int active;
    char product_a[ID_LEN];
    int min_quantity;

    char product_b[ID_LEN];
    int discount_percent;
}Promotion;

//allSyatem
typedef struct System{
    Product *product_head;
    Cart carts[MAX_CARTS];
    Promotion promotion;

    int next_batch_id;
    int revenue;
    int cogs;
    int gift_cost;
}System;

//function
Product *find_product(System*system,const char *product_id);

int setprice(System *system, const char *product_id, int price);

int query_system(System *system, const char *product_id);

void report_system(System *system);
#endif