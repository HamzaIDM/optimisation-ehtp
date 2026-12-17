import math

def afficheMatrice(A):
    for i in A:
        for j in i:
            print(f"{j:10.2f}", end=" ")
        print()


def TabInitSimplex(TabPh1, operateur_contraintes, b):
    nbr_sup_eql = operateur_contraintes.count(">=")

    list_sup_eql_index = []
    for i in range(len(operateur_contraintes)):
        if operateur_contraintes[i] == ">=":
            list_sup_eql_index.append(i)

    n0 = len(TabPh1)
    m0 = len(TabPh1[0])

    # Matrice identite pour les variables artificielles
    I = [[1.0 if i == j else 0.0 for j in range(n0)] for i in range(n0)]

    # Ajouter variables d'excès pour >=
    for k in list_sup_eql_index:
        for i in range(n0):
            if i == k:
                TabPh1[i].append(-1.0)
            else:
                TabPh1[i].append(0.0)

    # Ajouter variables artificielles (matrice identite I)
    for i in range(n0):
        TabPh1[i].extend(I[i])
        TabPh1[i].append(b[i])

    # Créer ligne objectif Phase 1

    m1 = len(TabPh1[0])

    null_vect = [0.0] * m1

    debut_art = m0 + nbr_sup_eql

    # Mettre -1 pour les variables artificielles des contraintes >= et =
    for i in range(n0):
        if operateur_contraintes[i] in (">=", "="):
            null_vect[debut_art + i] = -1.0

    TabPh1.append(null_vect)

    # Trouver les lignes avec variables artificielles
    list_un = []

    for i in range(m1 - 1):
        if TabPh1[-1][i] == -1.0:
            for j in range(n0):
                if TabPh1[j][i] == 1.0:
                    list_un.append(j)
                    break

    # Eliminer coefficients non nuls dans ligne objectif
    for val in list_un:
        for i in range(m1):
            TabPh1[-1][i] += TabPh1[val][i]

    return TabPh1


def variableEntrante(TabPh1, n0):
    m1 = len(TabPh1[0])
    ind_max = 0

    # Chercher dans toutes les colonnes sauf b
    for i in range(1, m1 - 1):
        if TabPh1[-1][ind_max] < TabPh1[-1][i]:
            ind_max = i

    return ind_max if TabPh1[-1][ind_max] > 0 else None


def variableSortante(TabPh1, n0):
    ind_variable_entrante = variableEntrante(TabPh1, n0)

    if ind_variable_entrante is None:
        return None

    n1 = len(TabPh1)

    List_div = []

    for i in range(n1 - 1):
        if TabPh1[i][ind_variable_entrante] > 0:
            List_div.append(TabPh1[i][-1] / TabPh1[i][ind_variable_entrante])
        else:
            List_div.append(math.inf)

    if all(x == math.inf for x in List_div):
        print("Probleme non borne")
        return None

    ind_variable_sortante = 0

    for i in range(1, len(List_div)):
        if List_div[i] < List_div[ind_variable_sortante]:
            ind_variable_sortante = i

    return ind_variable_sortante


def pivotage(TabPh1, n0):
    ind_var_entr = variableEntrante(TabPh1, n0)
    ind_var_sort = variableSortante(TabPh1, n0)

    if ind_var_sort is None:
        print("Arret : probleme non borne ou infaisable")
        return False

    pivot = TabPh1[ind_var_sort][ind_var_entr]

    n1 = len(TabPh1)
    m1 = len(TabPh1[0])

    for col in range(m1):
        TabPh1[ind_var_sort][col] /= pivot

    for i in range(n1):
        if i != ind_var_sort:
            facteur = TabPh1[i][ind_var_entr]
            for j in range(m1):
                TabPh1[i][j] -= facteur * TabPh1[ind_var_sort][j]

    afficheMatrice(TabPh1)
    print()

    return True

def Simplexe(TabPh1, n0):

    ind_var_entr = variableEntrante(TabPh1, n0)

    while ind_var_entr is not None:
        resultat = pivotage(TabPh1, n0)
        if not resultat:
            return False
        ind_var_entr = variableEntrante(TabPh1, n0)

    return True


def elemineVarArti(TabPh1, nbr_sup_eql, n0, m0, operateur_contraintes):
    debut_art = m0 + nbr_sup_eql

    decalage = 0  # Pour compenser la suppression de colonnes

    for i in range(n0):
        if operateur_contraintes[i] in (">=", "="):
            for j in range(len(TabPh1)):
                del TabPh1[j][debut_art + i - decalage]
            decalage += 1


def ModificationDerniereLigne(TabPh1, c, m0):
    # Reinitialiser toute la ligne objectif
    for i in range(len(TabPh1[0])):
        TabPh1[-1][i] = 0.0

    # Mettre les coefficients de la fonction objectif
    for i in range(m0):
        TabPh1[-1][i] = c[i]


def AnnulerCoeffNnullObj(TabPh1):
    Liste_index_lignes = []
    Liste_index_colonnes = []

    # Identifier les colonnes qui sont des variables de base
    for j in range(len(TabPh1[0]) - 1):
        count_un = 0
        count_non_zero = 0
        index_one = -1

        for i in range(len(TabPh1) - 1):
            if TabPh1[i][j] != 0:
                count_non_zero += 1
                if TabPh1[i][j]  == 1:
                    count_un += 1
                    index_one = i

        # Variable de base : exactement UN seul 1 et tous les autres = 0
        if count_un == 1 and count_non_zero == 1:
            Liste_index_lignes.append(index_one)
            Liste_index_colonnes.append(j)

    # Annuler les coefficients dans la ligne objectif
    for k in range(len(Liste_index_colonnes)):
        ligne = Liste_index_lignes[k]
        colonne = Liste_index_colonnes[k]

        coeff_obj = TabPh1[-1][colonne]

        if coeff_obj != 0:
            for i in range(len(TabPh1[0])):
                TabPh1[-1][i] -= coeff_obj * TabPh1[ligne][i]


def Phase2(TabPh1, n0, c, m0):

    print("\n=== PHASE 2 ===\n")

    ModificationDerniereLigne(TabPh1, c, m0)
    print("Tableau apres modification de la ligne objectif:")
    afficheMatrice(TabPh1)
    print()

    AnnulerCoeffNnullObj(TabPh1)
    print("Tableau apres annulation des coefficients:")
    afficheMatrice(TabPh1)
    print()

    resultat = Simplexe(TabPh1, n0)

    if resultat:
        print(f"\nValeur optimale: z = {-TabPh1[-1][-1]:.2f}")

    return resultat


def main():
    A = [
        [0, 1, 0],
        [0, 0, 1],
        [5 , -7 , -25],
        [1, 1, 1]
    ]

    b = [6, 4 , 0 , 18]

    c = [9000 , 7000 , 5000]

    operateur_contraintes = ["<=", "<=" , "<=", "="] # L'ordre des operateurs ici est important

    print("=== PHASE 1 ===\n")

    TabPh1 = [[j for j in i] for i in A]

    TabInitSimplex(TabPh1, operateur_contraintes, b)

    print("Tableau initial Phase 1:")
    afficheMatrice(TabPh1)
    print()

    resultat = Simplexe(TabPh1, len(A))

    if TabPh1[-1][-1] != 0:
        print("Solution impossible!!\n")
        resultat = False

    if resultat:
        print("Solution optimale atteinte")
        print("\nPhase 1 terminee avec succes - Solution de base realisable trouvee")

        elemineVarArti(TabPh1, operateur_contraintes.count(">="), len(A), len(A[0]), operateur_contraintes)

        Phase2(TabPh1, len(A), c, len(A[0]))

    else:
        print("\nPhase 1 echouee - Probleme infaisable ou non borne")


if __name__ == "__main__":
    main()

