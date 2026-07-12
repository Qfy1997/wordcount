#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct vocabulary {
    int count;
    int id;
    char word[1000];
} VOCAB;

void Memory_Address_Swap(VOCAB *a, VOCAB *b) {
    VOCAB t =*a;
    *a = *b;
    *b = t;
}

int local_operation(VOCAB arr[], int left, int right) {
   int pivot_count = arr[left].count; 
   int prev = left, cur = left + 1;
   while (cur <= right) {
       if (arr[cur].count > pivot_count && ++prev != cur) Memory_Address_Swap(&arr[prev], &arr[cur]);
       cur++;
   }
   Memory_Address_Swap(&arr[left], &arr[prev]);
   return prev;
}

void SortViaNonRecursive(VOCAB arr[], int left, int right) {
   int stack[1000]; 
   int top = -1;
   stack[++top] = left;
   stack[++top] = right;
   while (top >= 0) {
       right = stack[top--];
       left = stack[top--];
       if (left >= right) continue;
       int pivotIndex = local_operation(arr, left, right);
       if (pivotIndex + 1 < right) {
           stack[++top] = pivotIndex + 1;
           stack[++top] = right;
       }
       if (pivotIndex - 1 > left) {
           stack[++top] = left;
           stack[++top] = pivotIndex - 1;
       }
   }
}


int get_word(char *word, FILE *fin) {
    int i = 0, ch;
    for ( ; ; ) {
        ch = fgetc(fin);
        if (ch==' '|| ch==EOF) break;
        if (i < 1000)
          word[i++] = ch; // don't allow words to exceed MAX_STRING_LENGTH
    }
    word[i]='\0';
    
    return 0;
}

int search(VOCAB *a,char* k, int sz){
    int left=0;
    int right=sz-1;
    int ret;
    while (left<right)
    {
        ret = strcmp(k, a[left].word);
        if(ret==0) return left;
        left++;
    }
    return -1;
}



int get_counts() {
    int i = 0, j = 0, vocab_size = 250,max_vocab=0;
    // char format[1000];
    char str[1000];
    VOCAB *vocab;
    FILE *fid = stdin;
    vocab = malloc(sizeof(VOCAB) * vocab_size);
    while ( ! feof(fid)) {
        // Insert all tokens into struct
       int a = get_word(str,fid);
       if(!a&&str[0]!='\0'){
            // printf("%s\n",str);
            if (j>=vocab_size) {
                vocab_size += 250;
                vocab = (VOCAB *)realloc(vocab, sizeof(VOCAB) * vocab_size);
            }
            // printf("%s\n",str);
            int ret = search(vocab,str,j);
            // search(vocab,str,j);
            if(ret!=-1){
                // printf("ret:%d\n",ret);
                vocab[ret].count+=1;
                continue;
            }
            for (int k=0;k<1000;k++){
                if (str[k]=='\0') break;
                vocab[j].word[k]=str[k];
            }
            vocab[j].id=j;
            vocab[j].count=1;
            j++;
            // printf("pre j:%lld ",j);
       }
    }
    SortViaNonRecursive(vocab, 0, j);
    for (int k=0;k<j;k++) printf("%s count:%d, correspond id:%d\n",vocab[k].word,vocab[k].count,vocab[k].id); 
    
    free(vocab);
    return 0;
}


int main(int argc, char **argv) {
    return get_counts();
}