#include "inverted_search.h"

int search_database(MainNode *hash_table[], char *word)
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
            printf("Word Found\n");
            SubNode *s_temp = temp->sub_link;
            while(s_temp)
            {
                printf("File : %s Count : %d\n",
                        s_temp->fname,
                        s_temp->word_count);
                s_temp = s_temp->sub_link;
            }
            return SUCCESS;
        }
        temp = temp->main_link;
    }
    printf("Word not found\n");
    return FAILURE;
}