#include "battleship.h"
#include <stdio.h>


int hit(struct rules rules, struct position pos,
        int fleet_size, struct ship fleet[]){
  int tab[3] = {'#', 'X', ' '};
  int i = rand()%3;
  return tab[i];
  }

static const char* const ship_labels[] = {
    "Destroyer", "Submarine", "Cruiser", "Battleship", "Carrier"
};

static struct rules basic_rules = {
    { 2, 2, 1, 1, 1 },
    { 2, 1, 3, 4, 5 },
};

const char* ship_label(enum ship_kind k){
  if (k >= DESTROYER && k < LAST_SHIP)
    return ship_labels[k];
  return "??????";     
}

int main(int argc, char* argv[]){
  
  struct dimension dim = {10, 10};
  print_grid(basic_rules, 0, NULL, dim);
  printf("\n");
  
  struct ship ship = {DESTROYER, {2, 5}, HORIZONTAL};
  print_ship(basic_rules, ship);
  
  struct ship my_fleet[] = {
    {DESTROYER, {4, 4}, HORIZONTAL},
    {CARRIER, {1, 1}, VERTICAL}
  };
  
  printf("\n");
  return 0;
}
