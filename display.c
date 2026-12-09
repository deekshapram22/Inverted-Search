#include "inverted_search.h"
void display_database(MainNode *hash_table[])
{
    for(int i = 0; i < HASH_SIZE; i++)
    {
        MainNode *temp = hash_table[i];
        while(temp)
        {
            printf("\nWord : %s", temp->word);
            printf("\nFile Count : %d", temp->file_count);
            SubNode *s_temp = temp->sub_link;
            while(s_temp)
            {
                printf("\nFile : %s \nCount : %d",
                        s_temp->fname,
                        s_temp->word_count);
                s_temp = s_temp->sub_link;
            }
            printf("\n");
            temp = temp->main_link;
        }
    }
}