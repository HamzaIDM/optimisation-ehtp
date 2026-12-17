import math

def matrix(A , n , m):
    for i in range(n):
        for j in range(m):
            A[i][j] = float(input("A["+str(i+1)+"]["+str(j+1)+"] = "))
    return A

def print_matric(A):
    for row in A:
        for val in row:
            print(f"{val:10.2f}", end=" ")
        print()

def print_vect(a):
    for i in a:
        print(f"{i:10.2f}", end=" ")

def ind_variable_entrante(A , n , m):
    ind_max = 0
    for i in range(1,m-n):
        if A[n-1][ind_max] < A[n-1][i]:
            ind_max = i
    return ind_max

def ind_variable_sortante_pivot(A , n , m):

    imvfo = ind_variable_entrante(A,n,m)

    L_min = []
    for i in range(n-1):
        if A[i][imvfo] > 0:
            L_min.append(A[i][m-1] / A[i][imvfo])
        else:
            L_min.append(math.inf)

    if min(L_min) == math.inf:
        print("Pas de solution!!\n")
        exit(0)

    ind_min = 0
    for i in range(1,len(L_min)):
        if L_min[i] < L_min[ind_min]:
            ind_min = i

    return ind_min , A[ind_min][imvfo]

def pivotage(A , n , m , ivsL , ive,pivot):

    #division de la ligne de la variable sortante par le pivot
    for i in range(m):
        A[ivsL][i] /= pivot

    for i in range(n):
        if i != ivsL:
            facteur = A[i][ive]
            for j in range(m):
                A[i][j] = A[i][j] - facteur * A[ivsL][j]
    return A

def simplexe(tab_A , n , m ,n0, m0):
    while True:
        print()
        neg = 0
        for i in range(m0):
            if tab_A[n-1][i] <= 0:
                neg += 1

        if neg == m0:
            break

        # indice variable entrante
        ive = ind_variable_entrante(tab_A, n, m)

        # indice variable sortante column
        ivsC = n0 + ind_variable_sortante_pivot(tab_A, n, m)[0]

        # indice variable sortante ligne

        ivsL = ind_variable_sortante_pivot(tab_A, n, m)[0]
        # pivot
        pivot = ind_variable_sortante_pivot(tab_A, n, m)[1]

        pivotage(tab_A,n,m,ivsL,ive,pivot)

        for i in range(n):
            tab_A[i][ivsC], tab_A[i][ive] = tab_A[i][ive], tab_A[i][ivsC]

        print_matric(tab_A)

def main():
    n0 = int(input("Number of rows: "))
    m0 = int(input("Number of columns: "))

    A = [[6, 2, 0],
         [4, 2, 0],
         [0, 6, 10]]

    b = [900, 300, 540]

    c = [1000, 800, 500]

    I = [[ (0 if  i!= j else 1) for i in range(n0)] for j in range(n0)]

    # A copy of A
    tab_A = [[A[i][j] for j in range(m0)] for i in range(n0)]

    # Constitution du tableau initial de simplex
    for i in range(n0):
        tab_A[i].extend(I[i])
        tab_A[i].append(b[i])

    vect_init = [0 for _ in range(n0)]

    obj_sol = c.copy()

    obj_sol.extend(vect_init)
    obj_sol.append(0)

    #terminer le tableau initial de simplex
    tab_A.append(obj_sol)

    # Affichage tableau initial de simplex
    print_matric(tab_A)

    n = len(tab_A)
    m = len(tab_A[0])

    simplexe(tab_A, n, m,n0, m0)
    print(f"La solution optimal du tableau du simplex est: {-tab_A[n-1][m-1]}")

if __name__ == "__main__":
    main()

