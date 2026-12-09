#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define HASH_SIZE 27
#define SUCCESS 0
#define FAILURE -1

typedef struct file_node
{
    char fname[50];
    struct file_node *link;
}FileNode;

typedef struct sub_node
{
    char fname[50];
    int word_count;
    struct sub_node *sub_link;
}SubNode;

typedef struct main_node
{
    char word[50];
    int file_count;
    SubNode *sub_link;
    struct main_node *main_link;
}MainNode;

/* file list */
int insert_last(FileNode **head, char *fname);
void print_list(FileNode *head);

/* database */
int create_database(MainNode *hash_table[], FileNode *head);

/* operations */
void display_database(MainNode *hash_table[]);
int search_database(MainNode *hash_table[], char *word);
int save_database(MainNode *hash_table[], char *fname);
int update_database(MainNode *hash_table[], char *fname);

#endif