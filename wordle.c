#include <assert.h>
#include <stdatomic.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>

#define ResultGreen     1
#define ResultYellow    2
#define ResultRed       4
#define max             1379
#define ClrRed          "\033[31m"
#define ClrYellow       "\033[33m"
#define ClrGreen        "\033[32m"
#define ClrStop         "\033[0m"
#define ValOk           0
#define ValBadInput     1
#define ValNoSuchWord   2


typedef char ValResult;
typedef char Result;
static char words[max][5];
bool continuation;
int rounds;
bool corrects[5];
bool win;


void gameloop(char*);
void prompt(char*);
void seed(void);
char *randomword(int);
Result checkChar(char, int, char*);
bool isin(char, char*);
Result* checkWord(char*, char*);
void print_results(Result*, char*, char*);
int readFile(char*);
char* readLine(void);
ValResult validator(char*);
bool strcmp_(char* ,char*);

bool strcmp_(char* str1, char* str2){
   int s, i;
   for(i=s=0;i<5;i++)
      if(str1[i]==str2[i])
         s++;

   return (s==5);
}

ValResult validator(char* word){
   int n, i;
   bool ret;


   n = strlen(word);
   if(n != 5)
      return ValBadInput;

   ret = false;
   for(i=0;i<max;i++){
      if(strcmp_(words[i], word)){
         ret = true;
         break;
      }
   }

   if(ret)  return ValOk;

   return ValNoSuchWord;
}

bool isin(char guess, char* word){
   bool ret;
   int i;
   ret = false;
   int size = strlen(word);
   for(i=0; i<size; i++){
      if(word[i] == guess){
         ret = true;
         break;
      }
   }

   return ret;
}

Result checkChar(char guess, int idx, char* word){
   char correct;
   correct = word[idx];

   if(correct == guess){
      corrects[idx] = true;
      return ResultGreen;
   }

   if(isin(guess, word))
         return ResultYellow;

   return ResultRed;
}

Result* checkWord(char* guess, char* word){
   static Result res[5];
   int i;
   for(i=0;i<5;i++){
      res[i] = checkChar(guess[i], i, word);
      printf("%c", res[i]);
   }

   return res;
}

void prompt(char* correctword){

   int i;

   for(i=0;i<5;i++){
      switch (corrects[i]) {
         case false:
            printf("-");
            break;

         case true:
            printf("%c", correctword[i]);
            break;
      }
   }

   printf("\n%d>>", 5-rounds);
   fflush(stdout);
   return;
}

void print_results(Result* res, char* guess, char* correct){
   int i;

   for(i=0;i<5;i++){
      switch (res[i]) {
         case ResultGreen:
            printf("%s%c%s", ClrGreen, guess[i], ClrStop);
            break;

         case ResultYellow:
            printf("%s%c%s", ClrYellow, guess[i], ClrStop);
            break;

         case ResultRed:
            printf("%s%c%s", ClrRed, guess[i], ClrStop);
            break;

         default:
            printf("Unknown value: %d\n", res[i]);
            break;
      }
   }
   printf("\n");
   return;
}

int readFile(char* fileName){
   char buf[8];
   int i;
   FILE *fd;

   fd = fopen(fileName, "r");
   if(!fd){
      perror("fd");
      return -1;
   }

   i = 0;
   memset(buf, 0, 8);

   while(fgets(buf, 7, fd)) {
      int size = strlen(buf);
      if(size<1){
         memset(buf, 0, 8);
         continue;
      }

      size--;
      buf[size] = 0;
      if(size != 5){
         memset(buf, 0, 8);
         continue;
      }

      for(int j=0;j<5;j++)
         words[i][j] = buf[j];

      memset(buf, 0, 8);
      i++;

      if(max<=i)
         break;
   }

   fclose(fd);

   return i;

}

void seed(){
   int id = getpid();
   srand(id);
   return;
}

char *randomword(int m){
   int x;
   static char word[8];

   x = rand() % m;
   word[0] = words[x][0];
   word[1] = words[x][1];
   word[2] = words[x][2];
   word[3] = words[x][3];
   word[4] = words[x][4];
   word[5] = 0;

   return word;
}

char *readLine(){
   static char buf[8];
   int size;

   memset(buf, 0, 8);
   fgets(buf, 8, stdin);
   size = strlen(buf);
   assert(size > 0);
   size--;
   buf[size] = 0;
   // printf("\nword:%s size:%d\n", buf, size);

   return buf;
}

void gameloop(char* correct){
   char* input;
   Result *res;
   ValResult valresult;
   int i,c;

   // printf("The correct word is '%s'\n\n", correct);

   prompt(correct);
   input = readLine();
   valresult = validator(input);
   switch(valresult){
      case ValBadInput:
         printf("bad input\n");
         return;

      case ValNoSuchWord:
         printf("No such word. Only enter 5 letter english word\n");
         rounds++;
         return;

      default:
         break;
   }

   res = checkWord(input, correct);

   for(i=c=0;i<5;i++)
      if(corrects[i])
         c++;

   print_results(res, input, correct);

   if(c==5){
      win = true;
      continuation = false;
      return;
   }

   rounds++;
   if(rounds > 4){
      win = false;
      continuation = false;
      return;
   }

   return;
}

int main(int argc, char *argv[]){
   int n;
   char *p;

   seed();

   corrects[0] = false;
   corrects[1] = false;
   corrects[2] = false;
   corrects[3] = false;
   corrects[4] = false;

   rounds = 0;
   win = false;
   continuation = true;
   n = readFile("words.5w.txt");
   assert(!(n < 0));
   p = randomword(n);
   printf("\nPlease guess a 5 letter english word\n");

   while(continuation)
      gameloop(p);

   printf("The correct word is '%s'\n", p);
   if(win)
      printf("Congratulations! You won");
   else
      printf("You lost. Game over. Better luck next again");

   return 0;
}
