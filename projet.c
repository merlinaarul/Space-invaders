#include <stdio.h>
#include <stdlib.h>
#include <libTableauNoir.h>
#include <stdbool.h>





typedef struct {
  int x1;
  int y1;
  int x2;
  int y2;
  int envie;
} coord_t;

typedef struct{
  coord_t vivants[5][11];
  int nb_aliens; 
}vivant_t;



typedef struct {
  coord_t shoot;
  int utilise;
  int touche2;
  int temps;
}aliensproj_t;

typedef struct {
  int x1;
  int y1;
  int x2;
  int y2;
  int touche;
  int affiche;
}projectile_t;




typedef struct{
  float vitesseX;
 
}moving_t;

  
typedef struct {
  int x1;
  int y1;
  int dead;
} vaisseau_t;

typedef struct{
  int x1;
  int y1;
  int collision;
  int collision2;
  int collision3;
  int collision4;
  int collision5;
  int collision6;
}bouclier_t;


typedef struct {
  int affiche;
  coord_t aliens;
  coord_t obj;
  vaisseau_t v;
  projectile_t p;
  vivant_t vie;
  aliensproj_t a;
  moving_t direction;
  bouclier_t b;
  Image img_alien;
  Image img_vaisseau;
  Image img_alien2;
  Image img_alien3;
  Image img_explosion;
  Image img_bouclier;
  Image img_bouclier1;
  Image img_bouclier2;
  Image img_bouclier3;
  Image img_bouclier4;
  Image img_bouclier5;
  Image img_bouclier6;
  Image img_premiere_page;
  Image img_fond_aliens;
  Image img_score;
  Image img_vie;
  Image img_point_10;
} donnees_t;



donnees_t initialiser ();
void  maj_aliens ( donnees_t *donnees);
void vaisseau (donnees_t *d);
void avancer (donnees_t *d);
void avancer_gauche (donnees_t *d);
void avancer_droite(donnees_t *d);
void afficher_aliens (donnees_t *d);
void afficher_vaisseau (donnees_t *d);
void maj(donnees_t *d);
void afficher_proj(donnees_t *d);
void afficher_bouclier1(donnees_t *d);
void collision_bouclier(donnees_t *d);
void collision_aliens (donnees_t *d);
void image_fond(donnees_t * d);
void afficher_proj(donnees_t *d);
void maj_proj_aliens(donnees_t *d);
void projectile_aliens(donnees_t *d);
void compteur_points (donnees_t *d);
void afficher_bouclier2 (donnees_t *d);




int  main(){
  creerTableau ();
  fixerModeBufferisation (1);
  fixerTaille (1000,1000);
 
  donnees_t donnees = initialiser();
  while (!fermetureDemandee()) {
    image_fond(&donnees);
    projectile_aliens(&donnees);
    maj_proj_aliens(&donnees);
    afficher_aliens(&donnees);
    collision_aliens(&donnees);
    afficher_proj(&donnees);
    compteur_points(&donnees);
    maj(&donnees);
    afficher_vaisseau(&donnees);
    afficher_bouclier1(&donnees);
    //afficher_bouclier2(&donnees);
    collision_bouclier(&donnees);
    tamponner ();
    effacerTableau();
  
  }
}



donnees_t initialiser () {
  donnees_t donnees = {
    .affiche = 1,
    .aliens = {-495,370},
    .v = {-200, -350, 1},
    .p = {-200, -350},
    .vie = {.nb_aliens = 55},
    .direction = {.vitesseX = 1},
    .b = {-450,-260, 1, 1, 1, 1, 1, 1},
    .img_alien = chargerImage ("../media/alienhaut.png"),
    .img_vaisseau = chargerImage("../media/vaisseau.png"),
    .img_alien2 = chargerImage("../media/aliensrose.png"),
    .img_alien3 = chargerImage ("../media/aliens2.png"),
    .img_explosion = chargerImage("../media/explosion.png"),
    .img_bouclier = chargerImage("../media/bouclier.png"),
    .img_bouclier1 = chargerImage ("../media/Bcoll1.png"),
    .img_bouclier2 = chargerImage ("../media/Bcoll2.png"),
    .img_bouclier3 = chargerImage ("../media/Bcoll3.png"),
    .img_bouclier4 = chargerImage ("../media/Bcoll4.png"),
    .img_bouclier5 = chargerImage ("../media/Bcoll5.png"),
    .img_bouclier6 = chargerImage ("../media/Bcoll6.png"),
    .img_fond_aliens = chargerImage ("../media/fond.jpg"),
    .img_score = chargerImage ("../media/score.png"),
    .img_vie = chargerImage ("../media/vie.png"),
    .img_fond_aliens = chargerImage ("../media/aliens_fond.png"),
    .img_point_10 = chargerImage ("../media/point10.png"),
  };

  

  // tableau d'aliens
 
  
  // int aliensCount = 0;
  coord_t alien = donnees.aliens;
  int i;
  int j;
  for( i =0; i < donnees.vie.nb_aliens/11; i++){
    for(j=0; j<donnees.vie.nb_aliens/5 ; j++){
   
      donnees.vie.vivants[i][j].x1 = alien.x1+ 55*j;
      donnees.vie.vivants[i][j].y1 = alien.y1 - 50*i;
      donnees.vie.vivants[i][j].envie = 1;
    
      /* printf (" %f | %f || ", donnees.vie.vivants[i][j].x1, donnees.vie.vivants[i][j].y1);
	 ++ aliensCount;
	 printf("%d   ", aliensCount);*/
    
      
    }
  }
    

  return donnees;
}


 




void image_fond(donnees_t *d){
  /*Image fond_etoile = rotozoomImage(d->img_fond, 0, (3000. /tn_largeur(d->img_fond)), (900. /tn_hauteur(d->img_fond))); 
    afficherImage (fond_etoile, 0, 0);*/
  Image score_ = rotozoomImage (d->img_score, 0, (150./ tn_largeur(d->img_score)), (80./ tn_hauteur(d->img_score)));
   afficherImage( score_, -480, 470);

  Image vie_ = rotozoomImage (d->img_vie, 0, (150./ tn_largeur(d->img_vie)), (45./ tn_hauteur(d->img_vie)));
  afficherImage( vie_, 200, 463);
  choisirTypeStylo(5,255,30,0);
     tracerRectangle (-550,-420,550,-420);
  
}
  



void afficher_vaisseau (donnees_t *d){
  EtatSourisClavier esc = lireEtatSourisClavier();
  d->affiche = 1;
  int hauteur = tn_hauteur(d->img_vaisseau);
  int largeur = tn_largeur(d->img_vaisseau);
  Image vaisseau = rotozoomImage(d->img_vaisseau, 0, (70. /largeur), (50. /hauteur));
  if(d->v.dead == 1){
    afficherImage (vaisseau, d->v.x1, d->v.y1);
    if (esc.touchesClavier[79] == 1 && d->v.x1 < 250){
      avancer_droite (d);

    }else if (esc.touchesClavier[80] == 1 && d->v.x1 > -600 ){
      
      avancer_gauche(d);
     
	       
      d->affiche = 1;
    }
  }
}


void avancer_gauche ( donnees_t *d){
  d->v.x1 = d->v.x1 -5;
  
  
}


void avancer_droite (donnees_t *d){
  d->v.x1 = d->v.x1 +5;
 
	   
}


/*void afficher_bouclier2 (donnees_t *d){
  
Image bouclier1 = rotozoomImage(d->img_bouclier1, 0, (142./ tn_largeur(d->img_bouclier1)), (65./ tn_hauteur(d->img_bouclier1)));

  Image bouclier2 = rotozoomImage(d->img_bouclier2, 0, (30./ tn_largeur(d->img_bouclier2)), (13./ tn_hauteur(d->img_bouclier2)));

  // afficherImage (bouclier1, d->b.x1,d->b.y1);
  if( d->b.collision6 == 1){
    afficherImage (bouclier2, d->b.x1,d->b.y1);
  }
  }*/


void afficher_bouclier (donnees_t *d){
  for (int i =0; i<4; ++i){
    afficherImage (d->img_bouclier[d->b.collision[i]], d->b[i].x1, d->b[i].y1);
  }
}


	 
void afficher_bouclier1 (donnees_t *d){
  Image bouclier = rotozoomImage(d->img_bouclier, 0, (159./ tn_largeur(d->img_bouclier)), (80./ tn_hauteur(d->img_bouclier)));
  
  Image bouclier1 = rotozoomImage(d->img_bouclier1, 0, (142./ tn_largeur(d->img_bouclier1)), (65./ tn_hauteur(d->img_bouclier1)));

  
  afficherImage (bouclier1, d->b.x1,d->b.y1);
  if( d->b.collision == 1){
    afficherImage (bouclier, d->b.x1,d->b.y1);
  }

  afficherImage (bouclier1, d->b.x1 +250,d->b.y1);
  if( d->b.collision2 == 1){
    afficherImage (bouclier, d->b.x1 +250, d->b.y1);
  }

  afficherImage (bouclier1, d->b.x1 +490,d->b.y1);
  if (d->b.collision3 == 1){
    afficherImage (bouclier, d->b.x1 +490, d->b.y1);
   
    }


  afficherImage (bouclier1, d->b.x1 +720,d->b.y1);
  if (d->b.collision4 == 1){
    afficherImage (bouclier, d->b.x1 +720, d->b.y1);
  
  }
}





void collision_bouclier(donnees_t *d){
  bouclier_t bouclier = d->b;
 
  if(d->a.shoot.x1 +35 <= bouclier.x1 +159 && d->a.shoot.x1 +40 >= bouclier.x1 && d->a.shoot.y1 -37 >= bouclier.y1 -80 && d->a.shoot.y2- 55 <= bouclier.y1){
     
    d->b.collision = 0;
  }

    
  if (d->a.shoot.x1 +35 <= bouclier.x1 +409 && d->a.shoot.x1 +40 >= bouclier.x1 && d->a.shoot.y1 -37 >=bouclier.y1 -80  && d->a.shoot.y2- 55 <= bouclier.y1 ){

    d->b.collision2 = 0;
   
  }
   
  if (d->a.shoot.x1 +35 <= bouclier.x1 +649 && d->a.shoot.x1 +40 >= bouclier.x1 && d->a.shoot.y1 -37 >=bouclier.y1 -80  && d->a.shoot.y2- 55 <= bouclier.y1 ){

  d->b.collision3 =0;
  
  }
  
  if(d->a.shoot.x1 +35 <= bouclier.x1 +879 && d->a.shoot.x1 +40 >= bouclier.x1 && d->a.shoot.y1 -37 >= bouclier.y1 -80 && d->a.shoot.y2- 55 <= bouclier.y1){
 
  
    d->b.collision4 = 0;
   
    }

  /*if(d->a.shoot.x1 +35 <= bouclier.x1 +142 && d->a.shoot.x1 +40 >= bouclier.x1 && d->a.shoot.y1 -37 >= bouclier.y1 -65 && d->a.shoot.y2- 55 <= bouclier.y1){
 
  
    d->b.collision6 = 0;
    }*/

   
}


void afficher_proj (donnees_t *d){
  
  EtatSourisClavier esc = lireEtatSourisClavier();
				   
  if (esc.touchesClavier[44] == 1){
    d->p.touche = 1;
  }
  if(d->p.affiche){
      
    choisirTypeStylo (5, 255,255,255);
    tracerRectangle(d->p.x1 +35, d->p.y1-25, d->p.x2 +35, d->p.y2 -37);  
    
  }
}



void collision_aliens( donnees_t *d){

  int i, j;
  Image explosion = rotozoomImage (d->img_explosion, 0, (60./ tn_largeur(d->img_explosion)), (50./ tn_hauteur(d->img_explosion)));
  
  for(i=0; i< d->vie.nb_aliens/11; i++){
    for(j=0; j<d->vie.nb_aliens/5; j++){
      if(d->vie.vivants[i][j].envie == 1){
	if ( d->p.x1 +35 <= d->vie.vivants[i][j].x1 +55 &&  d->p.x1 +40 >= d->vie.vivants[i][j].x1 &&  d->p.y1 -25 >= d->vie.vivants[i][j].y1 -50 &&  d->p.y2 -37 <= d->vie.vivants[i][j].y1){
	 
	  d->vie.vivants[i][j].envie = 0;
	   afficherImage (explosion, d->vie.vivants[i][j].x1, d->vie.vivants[i][j].y1);
	   afficherImage (explosion, d->vie.vivants[i][j].x1, d->vie.vivants[i][j].y1);
	  d->p.touche = 0;
	 
	  //attendreNms (100);
	  
	}
      }
    }
  }
}



void maj ( donnees_t *dp){
  dp->p.affiche = 1;
  vaisseau_t vaisseau = dp->v;
  if (dp->p.touche == 0){
    dp->p.x1 = vaisseau.x1;
    dp->p.y1 =  vaisseau.y1;
    dp->p.x2 = vaisseau.x1;
    dp->p.y2 = vaisseau.y1;
  }else{
    dp->p.y1 =  dp->p.y1+14;
    dp->p.y2 =  dp->p.y2+14;
    if( dp->p.y1> 500){
      dp->p.touche = 0;
  
    }
  }
}


void projectile_aliens (donnees_t *d){
  vaisseau_t ship = d->v;
  for (int i=0; i<d->vie.nb_aliens/11; i++){
    for(int j=0; j<d->vie.nb_aliens/5; j++){
      if(d->vie.vivants[i][j].envie == 1){
	if( d->a.shoot.y1 > -400){
	  d->a.touche2 =1;
	}
      }
    } 
    if(d->a.utilise){
    
      choisirTypeStylo (5, 247,112,151);
      tracerRectangle(d->a.shoot.x1 +35, d->a.shoot.y1 -37, d->a.shoot.x2 +35, d->a.shoot.y2 -55);
      
    }
    if( d->a.shoot.x1 +35 <= ship.x1 +70 && d->a.shoot.x1 +40 >= ship.x1 && d->a.shoot.y1 -37 >= ship.y1 -50  && d->a.shoot.y2- 55 <= ship.y1){

      d->v.dead = 0;
      
    }
  }
}


void maj_proj_aliens (donnees_t *d){
 
  d->a.utilise = 1;
  int i,j;
  if (d->a.touche2 == 0){
    for(i=1; i<d->vie.nb_aliens/11; i++){
      for(j=1; j<d->vie.nb_aliens/5; j++){
   
	int r = rand() % 100;
	if(r==1){
	  d->a.shoot.x1 = d->vie.vivants[i][j].x1;
	  d->a.shoot.y1 = d->vie.vivants[i][j].y1;
	  d->a.shoot.x2 = d->vie.vivants[i][j].x1;
	  d->a.shoot.y2 = d->vie.vivants[i][j].y1;
	}
      }
    }
  }	
  else{
    d->a.shoot.y1 = d->a.shoot.y1- 5;
    d->a.shoot.y2 =  d->a.shoot.y2 -5;

    if (d->a.shoot.y1< -300 ){
      d->a.touche2 = 0;
     
    }
  }
}
    



void afficher_aliens(donnees_t *d){
 
  int i;
  int j;
  for( i =0; i <d->vie.nb_aliens/11 ; i++){
    for(j=0; j< d->vie.nb_aliens/5; j++){
      if(d->vie.vivants[i][j].envie == 1){
	d->vie.vivants[i][j].x1 += d->direction.vitesseX;
    
	coord_t aliens_plus_droite = d->vie.vivants[i][j];
	if( aliens_plus_droite.x1+ 70 >= 510 ||aliens_plus_droite.x1 <= -495 ){
	  d->direction.vitesseX *= -1;
	  d->vie.vivants[i][j].x1 += d->direction.vitesseX*2;
	  for(int k=0; k< d->vie.nb_aliens/11; k++){
	    for(int m=0; m< d->vie.nb_aliens/5; m++){
	    
	      d->vie.vivants[k][m].y1 -= 50;
	  
	    }
	  }
	}
      }
      if(d->vie.vivants[i][j].envie == 1){
	if( i==0){
	  Image alien_1 = rotozoomImage(d->img_alien, 0, (40. /tn_largeur(d->img_alien)), (40. /tn_hauteur(d->img_alien)));
	  afficherImage (alien_1, d->vie.vivants[i][j].x1, d->vie.vivants[i][j].y1 );
	}else if (i == 1 || i==3){
	  Image alien_2 = rotozoomImage(d->img_alien2, 0, (35. /tn_largeur(d->img_alien2)), (45. /tn_hauteur(d->img_alien2)));
	  afficherImage (alien_2, d->vie.vivants[i][j].x1, d->vie.vivants[i][j].y1 );
	}else if (i==2 || i==4){
	  Image alien_3 = rotozoomImage(d->img_alien3, 0, (35. /tn_largeur(d->img_alien3)), (40. /tn_hauteur(d->img_alien3)));
	  afficherImage (alien_3, d->vie.vivants[i][j].x1, d->vie.vivants[i][j].y1 );
	}
      }
    }
  }
}




void compteur_points (donnees_t *d){
  int points = 0;
  int i, j;
  for(i=0; i< d->vie.nb_aliens/11; i++){
    for(j=0; j<d->vie.nb_aliens/5; j++){
      if ( d->vie.vivants[i][j].envie == 0){
	++ points;
	if (points == 1){
	  Image point10  = rotozoomImage (d->img_point_10, 0, (130./ tn_largeur(d->img_point_10)), (40./ tn_hauteur(d->img_point_10)));
	  afficherImage( point10, -300, 450);
	}
      }
    }
  }
}
