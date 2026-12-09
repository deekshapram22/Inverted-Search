#include "inverted_search.h"

static int insert_word(MainNode *hash_table[], char *word, char *fname)
{
    int index;
    if(isalpha(word[0]))
        index = tolower(word[0]) - 'a';
    else
        index = 26;
    MainNode *temp = hash_table[index];
    while(temp)
    {
        if(strcmp(temp->word, word) == 0)
        {
            SubNode *s_temp = temp->sub_link;
            while(s_temp)
            {
                if(strcmp(s_temp->fname, fname) == 0)
                {
                    s_temp->word_count++;
                    return SUCCESS;
                }
                s_temp = s_temp->sub_link;
            }
            SubNode *new_sub = malloc(sizeof(SubNode));
            if(new_sub == NULL)
                return FAILURE;
            strcpy(new_sub->fname, fname);
            new_sub->word_count = 1;
            new_sub->sub_link = temp->sub_link;
            temp->sub_link = new_sub;
            temp->file_count++;
            return SUCCESS;
        }
        temp = temp->main_link;
    }
    MainNode *new_main = malloc(sizeof(MainNode));

    if(new_main == NULL)
        return FAILURE;
    strcpy(new_main->word, word);
    new_main->file_count = 1;
    SubNode *new_sub = malloc(sizeof(SubNode));
    if(new_sub == NULL)
        return FAILURE;
    strcpy(new_sub->fname, fname);
    new_sub->word_count = 1;
    new_sub->sub_link = NULL;
    new_main->sub_link = new_sub;
    new_main->main_link = hash_table[index];
    hash_table[index] = new_main;
    return SUCCESS;
}

/* check file already present or not */
int is_file_present(MainNode *hash_table[], char *fname)
{
    for(int i = 0; i < HASH_SIZE; i++)
    {
        MainNode *m_temp = hash_table[i];
        while(m_temp)
        {
            SubNode *s_temp = m_temp->sub_link;
            while(s_temp)
            {
                if(strcmp(s_temp->fname, fname) == 0)
                {
                    return SUCCESS;
                }
                s_temp = s_temp->sub_link;
            }
            m_temp = m_temp->main_link;
        }
    }
    return FAILURE;
}

int create_database(MainNode *hash_table[], FileNode *head)
{
    if(head == NULL){
        printf("File list is Empty. Cannot create Database.\n");
        return FAILURE;
    }
    FileNode *f_temp = head;

    while(f_temp)
    {
        /* skip already created files */
        if(is_file_present(hash_table, f_temp->fname) == SUCCESS)
        {
            printf("%s already present in database\n", f_temp->fname);

            f_temp = f_temp->link;
            continue;
        }
        FILE *fp = fopen(f_temp->fname, "r");
        if(fp == NULL)
        {
            f_temp = f_temp->link;
            continue;
        }
        char word[50];
        while(fscanf(fp, "%49s", word) != EOF)
        {
            int len = strlen(word);
            if(ispunct(word[len - 1]))
            {
                word[len - 1] = '\0';
            }
            insert_word(hash_table, word, f_temp->fname);
        }
        fclose(fp);
        f_temp = f_temp->link;
    }
    printf("Database created successfully\n");
    return SUCCESS;
}