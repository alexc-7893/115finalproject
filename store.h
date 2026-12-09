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


//Batch
typedef struct Batch{
    int batch_id;
    int quantity;
    int unit_cost;
    struct Batch *next;
}Batch;

//Product
typedef struct Product{
    char id[ID_LEN];
    char name[NAME_LEN];
    int price;
    Batch *batch_head;
    Batch *batch_tail;
    struct Product *next;
}Product;

//incart
typedef struct CartItem{
    Product *product;
    int quantity;
    struct CartItem *next;
}CartItem;

//cart
typedef struct Cart{
    char id[ID_LEN];
    CartItem *item_head;
    CartItem *item_tail;

    int active;
}Cart;

//promotion
typedef struct Promotion{
    int active;
    char product_a[ID_LEN];
    int min_quantity;

    char product_b[ID_LEN];
    int discount;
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
void init_system(System *system);
void free_system(System *system);

Product *find_product(System*system,const char *product_id);

int setprice(System *system, const char *product_id, int price);

int query_system(System *system, const char *product_id);

void report_system(System *system);

int set_promotion(System *system,const char *product_a,int min_quantity,const char *product_b,int discount_percent);

int create_cart(System*system,const char *cart_id);

int add(System *system,const char *cart_id,const char *product_id,int quantity,int *total_quantity);

int checkout(System *system, const char *cart_id);

void init_system(System *system);

void free_system(System *system);

int import_stock(System *system,const char *filename,int *imported_count);

int save(System *system,const char *filename);

int load(System *system,const char *filename);
#endif