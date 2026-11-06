-Classe mère Evenement (abstraite) : titre, date (AAAA-MM-JJ HH:MM), durée, prix, places vendables/réservées, salle.
    -reserver(nb) refuse quand la salle est pleine.
    -places_restantes(), recette().
    -chevauche() détecte une collision (même salle et créneaux qui se croisent).
    -afficher() et serialiser() gèrent la partie commune.
    -Le constructeur vérifie toutes les données (date impossible, prix négatif…) et lance une exception si c’est invalide.

-Sous-classes dans sous_Evenements/ : Concerts (liste_artiste, check_son_time), Theatres (pause, genre), Films (duree_projection, age), Fetes (genre). Chacune redéfinit type(), afficher() et serialiser().

-Prestations est volontairement pas codée : on la garde comme « nouveau type d’événement » à ajouter à la fin, pour compter les fichiers modifiés.

-Format de sauvegarde : une ligne par événement, TYPE;titre;date;duree;prix;vendables;reservees;salle;champs_spécifiques.

-Module Couleurs : affichage coloré dans le terminal avec des codes ANSI (pas de lib externe), activé aussi pour la console Windows.

-main.cpp de test : affichage polymorphe, sérialisation, réservations, collisions et données invalides. Tout fonctionne