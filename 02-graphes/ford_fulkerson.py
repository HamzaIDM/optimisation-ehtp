
# EXERCICE 1 : Recherche d'une chaine ameliorante

def chaine_ameliorante(capacites, matrice_flux):

    m = len(capacites)

    #On marque tous par -1 sauf la source marquee a 1
    marquage = [1] + [-1] * (m-1)

    #Tableau pred pour stocker les predecesseurs de chaque sommet
    pred = [-1] * m

    # Vecteur queue initialise avec la source
    queue = [0]

    arcs_directs = []
    arcs_indirects = []

    #Explorez les voisins j pour chaque sommet i du reseau
    idx = 0
    while idx < len(queue):
        i = queue[idx]
        idx += 1

        for j in range(m):
            if capacites[i][j] != 0 and matrice_flux[i][j] < capacites[i][j] and marquage[j] == -1:
                queue.append(j)
                marquage[j] = 1
                pred[j] = i
                arcs_directs.append((i, j))

            if capacites[j][i] != 0 and matrice_flux[j][i] > 0 and marquage[j] == -1:
                queue.append(j)
                marquage[j] = 0
                pred[j] = i
                arcs_indirects.append((j, i))

    Sp = m - 1 # Le puit
    if marquage[Sp] == -1:
        print(f"Le sommet {m} n'est pas atteint, pas de chaine ameliorante.")
        return None

    # Construction de la chaine ameliorante
    chaine = []
    i = Sp
    while i != 0:
        chaine.append(i)
        i = pred[i]
    chaine.append(0)
    chaine.reverse()  # inverser pour aller source -> puits

    print("la chaine ameliorante est :", chaine)

    # seulement les arcs qui sont dans la chaine
    directs_chaine = []
    indirects_chaine = []
    for k in range(len(chaine) - 1):
        i = chaine[k]
        j = chaine[k + 1]
        if (i, j) in arcs_directs:
            directs_chaine.append((i, j))
        else:
            indirects_chaine.append((j, i))

    print("les arcs directs sont :", directs_chaine)
    print("les arcs indirects sont :", indirects_chaine)

    return chaine

# EXERCICE 2 : Augmentation du flot

def augmentation_flot(capacites, matrice_flux, chaine):

    capacite_min = float('inf')

    for k in range(len(chaine) - 1):
        i = chaine[k]
        j = chaine[k + 1]

        if capacites[i][j] != 0:
            residuelle = capacites[i][j] - matrice_flux[i][j]
        else:
            residuelle = matrice_flux[j][i]

        if residuelle < capacite_min:
            capacite_min = residuelle

    print("capacite residuelle minimale :", capacite_min)

    for k in range(len(chaine) - 1):
        i = chaine[k]
        j = chaine[k + 1]

        if capacites[i][j] != 0:
            matrice_flux[i][j] += capacite_min
        else:
            matrice_flux[j][i] -= capacite_min

    valeur_flot = 0
    for j in range(len(capacites)):
        valeur_flot += matrice_flux[0][j]

    print("valeur du flot apres augmentation :", valeur_flot)
    print("matrice des flux apres augmentation :")
    for ligne in matrice_flux:
        print(ligne)

    print()
    return matrice_flux

# EXERCICE 3 : Implementation complete de l' algorithme de recherche de flot maximum

def flot_maximum(capacites):
    m = len(capacites)

    # intialiser la matrice_flux a 0
    matrice_flux = [ [0]*m for _ in range(m) ]
    """
    matrice_flux = [
                [0,10,8,7,0,0],
                [0,0,0,0,10,0],
                [0,0,0,3,5,0],
                [0,0,0,0,10,0],
                [0,0,0,0,0,25],
                [0,0,0,0,0,0]
            ]
    """

    while True:
        # Chercher une chaine ameliorante
        chaine = chaine_ameliorante(capacites, matrice_flux)

        # Si pas de chaine ameliorante, on s' arrete
        if chaine is None:
            break

        matrice_flux = augmentation_flot(capacites, matrice_flux, chaine)

    valeur_flot_max = 0
    for j in range(len(capacites)):
        valeur_flot_max += matrice_flux[0][j]

    print("\nFlot maximal :", valeur_flot_max)
    print("Matrice des flux finale :")
    for ligne in matrice_flux:
        print(ligne)

    return valeur_flot_max, matrice_flux


def main():

    capacites = [
                   [0, 15, 8, 10, 0, 0],
                   [0, 0, 0, 0, 10, 0],
                   [0, 0, 0, 7, 10, 0],
                   [0, 0, 0, 0, 10, 0],
                   [0, 0, 0, 0, 0, 45],
                   [0, 0, 0, 0, 0, 0]
                ]

    flot_maximum(capacites)

if __name__ == "__main__":
    main()