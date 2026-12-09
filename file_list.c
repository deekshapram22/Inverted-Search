#include "inverted_search.h"

int insert_last(FileNode **head, char *fname)
{
    FileNode *temp = *head;
    while(temp!=NULL)
    {
        if(strcmp(temp->fname, fname)==0)
        return FAILURE;
    temp=temp->link;
    } 
    FileNode *new = malloc(sizeof(FileNode));
    if(new == NULL)
        return FAILURE;
    strcpy(new->fname, fname);
    new->link = NULL;
    if(*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }
    // *temp = *head;
    // while(temp != NULL)
    // {
    //     if(strcmp(temp->fname, fname) == 0)
    //         return FAILURE;
    //     if(temp->link == NULL)
    //         break;
    //     temp = temp->link;
    // }
temp->link = new;
    return SUCCESS;
}

void print_list(FileNode *head)
{
    if(head == NULL)
    {
        printf("File list empty.\n");
        return;
    }
    FileNode *temp = head;
    while(temp)
    {
        printf("%s ->", temp->fname);
        temp = temp->link;
    }
    printf("NULL\n");
}