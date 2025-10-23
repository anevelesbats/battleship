#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "battleship.h"

static struct rules basic_rules = {
    { 2, 2, 1, 1, 1 },
    { 2, 1, 3, 4, 5 },
};

int main()
{
  int nbtour = 0;
  //int seed = init_rand(-1, "SEED"); 
  // printf("seed %d\n",seed);

  char buffer[100]={};
    
  // ask_position();
  struct rules rules= basic_rules;

  int fleet_size = sum(LAST_SHIP, rules.ships_count);
  struct ship fleet[fleet_size];

  
  struct dimension arene = {.width = 10 , .height = 10};
  struct position memory[arene.width * arene.height];

  //Choix du mode de jeu
  int mode = choose_mod(3);

  printf("\nSouhaitez vous afficher la carte des bateaux (mode debug)\n\n   1   : Oui \n Other : non\n\n");
  fgets(buffer, 100, stdin);
  int shipplan = buffer[0]-'1';

  //initialisation du tableau remaning_ship qui indique le nobre de bateau encore en jeu
  int remaning_ship[LAST_SHIP];
  for (int i = 0 ; i < LAST_SHIP ; ++i)
    remaning_ship[i] = rules.ships_count[i];

  //placement aléatoire de la flote
  rand_fleet(fleet, rules, arene);

  while(sum(LAST_SHIP, remaning_ship))
    {
      printf("\n\n");
      printf("Vous êtes aux coups %d \n", nbtour+1);
      printf("\n\n");
      
      print_grid_game(rules, fleet_size, fleet, arene, nbtour, memory);
      printf("\n\n");

      for(int i = 0 ; i<LAST_SHIP ; ++i)
	printf("%d : %s\n", remaning_ship[i], ship_label(i));
      printf("\n\n");
      

      if(!shipplan){
	print_grid(rules, fleet_size, fleet, arene);
	printf("\n\n");
	print_fleet(fleet_size, fleet, rules);
	printf("\n\n");
      }
      
      struct position fire_pos = fire_position_fct(arene, mode, memory, nbtour);
      
      printf("position de tir : ");
      print_position(fire_pos);
      printf("\n\n");
      
      int statu_pos = fire(rules, fire_pos, fleet_size, fleet);
      if(statu_pos>0)
	{
	  if(remaning_ship[statu_pos-1])
	    --remaning_ship[statu_pos-1];
	printf("Bravo !!\nLe %s est coulé",ship_label(statu_pos-1));
	}else if(statu_pos==-1)
	{
	  printf("Plouf !! \nTir dans l'eau");
	}else{
	printf("Crack !!\nTouché");
      }
      printf("\n\n");

      ++nbtour;
      
      //Mode séquentiel de jeu
      if (!mode)
	fgets(buffer, 100, stdin);
    }
  
  printf("Vous avez joué %d coups\n", nbtour);
  printf("!! END GAME !!\n\n");
  print_grid(rules, fleet_size, fleet, arene);
  printf("\n\n");
  print_fleet(fleet_size, fleet, rules);
  printf("\n\n");

  return 0;
} 








