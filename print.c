#include "battleship.h"

static const char* const ship_labels[] = {
    "Destroyer", "Submarine", "Cruiser", "Battleship", "Carrier"
};



/**Afficher la grille**/
void print_grid(struct rules rules, int fleet_size,const struct ship fleet[], struct dimension board){
  int y = 0;
  int tab[3] = {' ', '#', 'X'};
  printf("  0 1 2 3 4 5 6 7 8 9\n");
  while (y < board.height){
    printf("%c|", y + 'A');
    for(int x = 0; x < board.width; x++){
      struct position p = {x, y};
      int s = hit(rules, p, fleet_size, fleet) + 1;
      printf("%c|", tab[s]);
    }
    printf("\n");
    y++;
  }
}

void print_grid_game(struct rules rules, int fleet_size,const struct ship fleet[], struct dimension board, int nbtour, const struct position memory[]){
  int y = 0;
  int tab[4] = {'O', '#', 'X','~'};
  printf("  0 1 2 3 4 5 6 7 8 9\n");
  while (y < board.height){
    printf("%c|", y + 'A');
    for(int x = 0; x < board.width; x++){
      struct position p = {x, y};
      int s = 3;
      if(memoryforprint(p, nbtour, memory))
	s = hit(rules, p, fleet_size, fleet) + 1;
      printf("%c|", tab[s]);
    }
    printf("\n");
    y++;
  }
}

/**Afficher la position des bateaux**/
void print_position(struct position pos){
  printf("%c%d", 'A' + pos.y, pos.x);
}


/**Afficher les bateaux**/
void print_ship(const struct rules rules, struct ship ship){
  struct position new;
  enum ship_kind k = ship.kind;
  int life = remaining_life(rules, ship);
  printf("%s (%d/%d) ",
	 ship_label(k), life,
	 ship_size(rules, ship));
  print_position(ship.position);
  printf("-");
  if(ship.orientation == HORIZONTAL){
    new.y = ship.position.y;
    new.x = ship.position.x + ship_size(rules, ship) -1;
  }else{
    new.y = ship.position.y + ship_size(rules, ship) -1;
    new.x = ship.position.x;
  }
  print_position(new);
  printf("\n");
  }


void print_fleet(int fleet_size, const struct ship fleet[], struct rules rules){
  for (int i = 0; i < fleet_size; i++){
    print_ship(rules, fleet[i]);
  }
}

const char* ship_label(enum ship_kind k){  
  if (k >= DESTROYER && k < LAST_SHIP)  
    return ship_labels[k]; 
  return "??????";       
}



