#include "battleship.h"

/**
 * Le nom des bateaux sous forme de chaînes de caractères immutables.
 * Les entrées du tableau coïncident avec les valeurs de l'`enum ship_kind`
 */

/*static const char* const ship_labels[] = {
    "Destroyer", "Submarine", "Cruiser", "Battleship", "Carrier"
};
*/

/**
 * Les règles par défaut de la bataille navale.
 *
 * RQ : Ce ne sont pas les seules règles utilisées dans les tests.
 * RQ2: Ces règles sont statiques, i.e., si vous les changez, ceci ne changera
 *      pas celles utilisés par les tests.
 */

/*static struct rules basic_rules = {
    { 2, 2, 1, 1, 1 },
    { 2, 1, 3, 4, 5 },
};*/

int sum(int n, const int array[])
{
  int s = 0;
  for (int i = 0 ; i<n ; ++i)
    s += array[i];
  return s;
}

int inside(struct position pos, struct position origin, struct dimension dim)
{
  if ((pos.x >= origin.x) && (pos.x < (dim.width + origin.x)))
      if ((pos.y >= origin.y) && (pos.y < (dim.height + origin.y)))
	return 1;
  return 0;
}

void constrain(struct position *pos, struct dimension dim)
{
  struct position origin = {0,0};
  if(!inside(*pos, origin, dim))
    {
      if(pos->x >= dim.width)
	pos->x = dim.width-1;
      if(pos->y >= dim.height)
	pos->y = dim.height-1;
    }
}

int offset(struct position pos, struct position origin)
{
  return (pos.y - origin.y)+(pos.x - origin.x);
}

/**
 * Retourne la taille du bateau `ship` (en nombre de cases) en fonction d'une
 * règle du jeu.
 *
 * EX (Avec des règles par défaut): CARRIER => 5
 */
int ship_size(struct rules rules, struct ship ship)
{
  return rules.ships_size[ship.kind];
}

/**
 * Retourne une dimension représentant la taille du bateau `ship` et son
 * orientation.
 *
 * RQ: Tous les bateaux ne font qu'une case de large
 * EX (Avec des règles par défaut): CARRIER VERTICAL => {1, 5}
 */
struct dimension ship_dimension(struct rules rules, struct ship ship)
{
  struct dimension r;
  r.width = ship_size(rules, ship);
  r.height = 1;
  if (ship.orientation)
    {
    r.height = r.width;
    r.width = 1;
    }
  return r;
}

/**
 * Retourne le nombre de points de vie restant au bateau `ship`.
 * Si ce nombre est 0, on dit que le bateau est coulé.
 */
int remaining_life(struct rules rules, struct ship ship)
{
  int size = ship_size(rules, ship);
  return size - sum (size, ship.state);
}

struct position parse_position(const char *str)
{
  struct position r = {50, 50};
  
  for(int i=0 ; str[i]; i++){
    if( str[i] >= '0' && str[i] <= '9')
      r.x = str[i]-'0';
    else if( str[i] >= 'a' && str[i] <= 'z')
      r.y = str[i]-'a';
    else if( str[i] >= 'A' && str[i] <= 'Z')
      r.y = str[i]-'A';
  }
  return r;
}

struct ship *find_target(struct rules rules, struct position pos, int fleet_size, struct ship fleet[])
{
  int i = 0;
  while (!inside(pos,fleet[i].position,ship_dimension(rules, fleet[i])) && i < fleet_size)
    ++i;
  if (i < fleet_size)
    return &fleet[i];
  return NULL;
}

int hit(struct rules rules, struct position pos, int fleet_size, struct ship fleet[])
{
  struct ship *target = find_target(rules, pos, fleet_size, fleet);
  if(target)
    return target->state[offset(pos,target->position)];
  return -1;
}

int fire(struct rules rules, struct position pos, int fleet_size, struct ship fleet[])
{
    struct ship *target = find_target(rules, pos, fleet_size, fleet);
    if(target)
      {
	target->state[offset(pos,target->position)] = 1;
	if (remaining_life(rules, *target))
	  return 0;
	return target -> kind + 1;
      }
    return -1;
}

int ships_remaining(struct rules rules, int fleet_size, const struct ship fleet[], int remains[])
{
  int over = 0;
  
  for (int i = 0 ; i < LAST_SHIP ; i++)
    remains[i] = rules.ships_count[i];
  
  for (int i = 0 ; i < fleet_size ; ++i)
    {
      --remains[fleet[i].kind];
      if (remains[fleet[i].kind] < 0)
	over = 1;
    }

  if (over)
    return -1;
  else if (sum(LAST_SHIP, remains))
    return 1;
  return 0;
}

int ship_overlap(struct rules rules, struct ship ship, int fleet_size, const struct ship fleet[])
{
  int ship_siz = ship_size(rules, ship);
  struct position pos[ship_siz];
  pos[0] = ship.position;

  for(int i = 1 ; i < ship_siz ; ++i)
    {
      pos[i] = pos[i-1];
      if (ship.orientation)
	++pos[i].y;
      else
	++pos[i].x;
    }
  
  for(int i = 0 ; i < fleet_size ; ++i)
    {
      for (int j = 0 ; j < ship_siz ; ++j)
        if(inside(pos[j], fleet[i].position, ship_dimension(rules, fleet[i])))
            return i;
    }
  
  return -1;
}

void constrain_pos_ship(struct ship *ship, struct dimension dim, struct rules rules){
  struct dimension dim_ship = ship_dimension(rules, *ship);
  dim.width = dim.width - dim_ship.width + 1;
  dim.height = dim.height - dim_ship.height + 1;
  constrain(&(ship->position), dim);
}

struct position rand_position(struct dimension dim){
  struct position pos;
  pos.x = rand()%(dim.width);
  pos.y = rand()%(dim.height);
  return pos;
}

struct ship rand_ship(enum ship_kind kind, struct dimension dim, struct rules rules){
  struct ship ship;
  ship.kind = kind;
  ship.position = rand_position(dim);
  ship.orientation = rand()%2;
  for (int i = 0 ; i < LONGEST_SHIP; ++i)
    ship.state[i] = 0;
  constrain_pos_ship(&ship, dim, rules);
  return ship;
}

void rand_fleet(struct ship fleet[], struct rules rules, struct dimension dim){
  int h = 0;
  for(int i = 0 ; i < LAST_SHIP ; ++i)
    {
      for (int j = 0 ; j < rules.ships_count[i] ; ++j)
	{
	  fleet[h] = rand_ship(i, dim, rules);
	  while(ship_overlap(rules,fleet[h],h,fleet)!=-1)
	    fleet[h] = rand_ship(i, dim, rules);
	  ++h;
	}
    }
}

int fire_memory(struct position pos,int len_position, struct position fire[]){
  for(int i = 0; i < len_position; i ++){
    if(pos.x == fire[i].x && pos.y == fire[i].y)
      return 1;
    }
      fire[len_position].x = pos.x;
      fire[len_position].y = pos.y;
  return 0;
}

int memoryforprint(struct position pos,int len_position, const struct position fire[]){
  for(int i = 0; i < len_position; i ++)
    if(pos.x == fire[i].x && pos.y == fire[i].y)
      return 1;
  return 0;
}

struct position fire_position_fct(struct dimension dim, int Mjeu, struct position fire_mem[], int len_position)
{
  struct position fire_pos;
      
  switch(Mjeu){
  case 0 :
    fire_pos = rand_position(dim);
    while(fire_memory(fire_pos, len_position, fire_mem))
	  fire_pos = rand_position(dim);
    break;
  case 1 :
    fire_pos = rand_position(dim);
    while(fire_memory(fire_pos, len_position, fire_mem))
	  fire_pos = rand_position(dim);
    break;
  case 2 :
    fire_pos = ask_pos(dim);
    while(fire_memory(fire_pos, len_position, fire_mem))
      {
	printf("la position  ");
	print_position(fire_pos);
	printf(" a dejà était entrée\n\n");
	fire_pos = ask_pos(dim);
      }
    break;
    
  }
  return fire_pos;
    
}

int choose_mod(int nbmode){
  char buffer[100]={};
  printf("Quelle mode de jeu ? \n 0 : Full rand sequentiel \n 1 : Full rand automatique \n 2 : choix de tir\n\n");
  fgets(buffer, 100, stdin);
  int choos = buffer[0]-'0';
  while(choos > nbmode-1 || choos < 0)
    {
      printf("Le mode de jeu choisi n'est pas correct\n\n");
      printf("Quelle mode de jeu voulez vous ? \n\n 0 : Full rand sequentiel \n 1 : Full rand automatique \n 2 : choix de tir\n\n");
      fgets(buffer, 100, stdin);
      choos = buffer[0]-'0';
    }
  return choos;
}

struct position ask_pos(struct dimension dim)
 {
   struct position pos;
   char buffer[100]={};
   struct position origin = {0,0};
   printf("sur quelle position souhaitez vous fair feu ?\n");
   fgets(buffer, 100, stdin);
   pos = parse_position(buffer);
   while(!inside(pos, origin, dim))
     {
       printf("La position entrée ne fait pas partie de l'arène de jeu\n\n");
       printf("sur quelle position souhaitez vous fair feu ?\n");
       fgets(buffer, 100, stdin);
       pos = parse_position(buffer);
     }
   return pos;
 }
