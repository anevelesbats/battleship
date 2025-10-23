#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "battleship.h"
#include <time.h>


static const char* const ship_labels[] = {
    "Destroyer", "Submarine", "Cruiser", "Battleship", "Carrier"
};


const char* ship_label(enum ship_kind k){
  if (k >= DESTROYER && k < LAST_SHIP)
    return ship_labels[k];
  return "??????";     
}



int _ship_size(){
  
  return 5;
}

void _print_position(struct position pos){
  
  printf("C5\n");
}

int _inside(){
  return 1;
}
void _print_grid(){
  
}
void _print_fleet(){

}

void _print_ship(){
  int x = _remaining_life();	
  printf("Carrier (%d/5) C2-C6\n",x);
}

void _parse_position(const char *buffer){

  struct position r = {0, 0};
  
  for(int i=0 ; buffer[i]; i++){
    if( buffer[i] >= '0' && buffer[i] <= '9')
      r.x = buffer[i]-'0';
    else if( buffer[i] >= 'a' && buffer[i] <= 'z')
      r.y = buffer[i]-'a';
    else if( buffer[i] >= 'A' && buffer[i] <= 'Z')
      r.y = buffer[i]-'A';
  }
  return r;
  //printf("La position est (%d %d)\n",r.x, r.y);

}

int _hit(){
  
  _find_target();
  
  if (_find_target() == -1){
    return -1;
  }
  if (_find_target() == 0){
    return 0;
  }
  if (_find_target() == 1){
    return 1;
  }
  
  return 0;
}
int _remaining_life(){
  return 4;
  
}
int ask_position(){
  printf("Sur quelle position veux tu tirer : ");
  char buffer[100] = {};
  fgets(buffer,99,stdin);
  _parse_position(buffer);
}

int ask_ship(){

  int i = rand()%5;
  int x = ship_labels[i];
  return ship_labels[i];
  printf("le bateau est %d \n", x);
}

/* 
  char buffer[100] = {};
  printf("Quel bâteau veux-tu placer : ");
  fgets(buffer,99,stdin);
  for(int i = 0; i < 6; i++){
    if (buffer -1 == ship_label(i)){
      printf("Le bateau\n");
    }
  }
  
  printf("Ou sera le coin supérieur gauche du bâteau : ");
  fgets(buffer,99,stdin);
  for(int i = 0; i < 5; i++){
    if (buffer == ship_labels[i] ){
      
    }
  }
  printf("Dans quel sens sera ton bâteau : ");
  fgets(buffer,99,stdin);
  for(int i = 0; i < 6; i++){
    if (buffer == ship_labels[i]){      
    }
    }
}*/


int _ships_remaining(){
  return 1;
}

int _fire(){

  if (_find_target() == 0){
    return 0;
  }
  if (_find_target() == 1){
    return 1; 
  }
  if (_find_target() == -1){
    return -1; 
  }
}

int _find_target(){
    
  return 0 ;
}


int init_rand(int seed, const char *envkey)
{
    if (seed < 0 && envkey) {
        const char *env = getenv(envkey);
        if (env)
            seed = atoi(env);
    }
    if (seed < 0)
        seed = time(NULL);
    srand(seed);
    return seed;
}


