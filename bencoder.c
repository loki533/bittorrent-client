#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct BObject BObject;
BObject* decode(const char *data, int *pos);
char* decode_string(const char *data, int *pos);
long decode_int(const char *data, int *pos);

typedef struct Node
{
    BObject *obj;
    struct Node *next;
} Node;


typedef enum
{
    BSTRING,
    BINT,
    BLIST
} BType;

struct BObject
{
    BType type;

    union
    {
        char *string;
        long integer;
        Node* list;
    } value;

};

Node *new_node(BObject *obj)
{
    Node *node = malloc(sizeof(Node));

    node->obj = obj;
    node->next = NULL;

    return node;
}

void append(Node **head, BObject *obj)
{
    Node *node = new_node(obj);

    if(*head == NULL)
    {
        *head = node;
        return;
    }

    Node *curr = *head;

    while(curr->next)
        curr = curr->next;

    curr->next = node;
}

Node* decode_list(const char *data, int *pos)
{
    (*pos)++; // skip 'l'

    Node *head = NULL;

    while(data[*pos] != 'e')
    {
        BObject *item = decode(data, pos);

        append(&head, item);
    }

    (*pos)++; // skip ending 'e'

    return head;
}


BObject* decode(const char *data, int *pos)
{
    BObject *obj = malloc(sizeof(BObject));

    if(data[*pos] == 'l')
    {
        obj->type = BLIST;
        obj->value.list = decode_list(data, pos);
    }
    else if(data[*pos] == 'i')
    {
        obj->type = BINT;
        obj->value.integer = decode_int(data, pos);
    }
    else
    {
        obj->type = BSTRING;
        obj->value.string = decode_string(data, pos);
    }

    return obj;
}

char* decode_string(const char *data, int *pos)
{
    int len = 0;
    while(data[*pos] != ':')
    {
        len = len * 10 + (data[*pos] - '0');
        (*pos)++;
    }

    (*pos)++; // skip ':'

    char *result = malloc(len + 1);

    strncpy(result, data + *pos, len);

    result[len] = '\0';

    (*pos) += len;

    return result;
}


long decode_int(const char *data,int *pos){

    (*pos)++; //skips i
    long value = 0;

    while (data[*pos] != 'e'){
        value = value*10 + (data[*pos] - '0');
        (*pos)++;
    }

    (*pos)++;//skips e

    return value;
}


int main()
{
    char *test = "4:help";
    char *test1 = "i23e";

    int pos1 = 0;

    char *result1 = decode_string(test, &pos1);

    printf("%s\n", result1);

    free(result1);

    int pos2 = 0;

    long result2 = decode_int(test1, &pos2);

    printf("%ld\n", result2);

    int pos = 0;

    BObject *obj = decode("i42e", &pos);

    if(obj->type == BINT){
    printf("%ld\n", obj->value.integer);
    }

    free(obj);

    int pos3 = 0;

    BObject *list_obj = decode("l4:spami42ee", &pos3);

    if(list_obj->type == BLIST)
    {

        Node *curr = list_obj->value.list;

        while(curr)
        {
            if(curr->obj->type == BSTRING)
            {
                printf("STRING: %s\n",
                    curr->obj->value.string);
            }
            else if(curr->obj->type == BINT)
            {
                printf("INT: %ld\n",
                    curr->obj->value.integer);
            }

            curr = curr->next;
        }
    }

    return 0;
}
