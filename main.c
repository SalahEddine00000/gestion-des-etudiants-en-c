#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>
#include <float.h>
#include <time.h>
#define MAX_NB_ETUDION 100
#define MAX_STRING_SIZE 20
#define MIN_AGE 15
#define MAX_AGE 30
#define MIN_NOTE 0.0
#define MAX_NOTE 20.0
#define MIN_NB_MODULE 1
#define MAX_NB_MODULE 20
#define MIN_ID 1
#define MAX_ID 9999
#define pass printf("")
FILE *ptr_Global_info_CSV;
FILE *ptr_Etudion_info_CSV;
enum les_choix
{
    enum_AUTO = -1,
    enum_EXIT = 0,
    enum_Ajouter_un_Etudiant = 1,
    enum_Ajouter_N_Etudiant = 2,
    enum_Affichier_tout_les_Etudiant = 3,
    enum_Recherche_Etudiant_par_ID = 4,
    enum_Supprimer_un_Etudiant_par_ID = 5,
    enum_Supprimer_N_un_Etudiant_par_ID = 6,
    enum_Supprimer_tout_les_Etidiant = 7,
    enum_Modifier_un_Etudiant_par_ID = 8,
    enum_Modifier_N_un_Etudiant = 9,
    enum_Modifier_les_informatoin_globale = 10,
    enum_Tri = 11,
    enum_CLS = 12
}; // (...)
enum type_de_tri
{
    type_de_tri_ID,
    type_de_tri_ID_R,
    type_de_tri_NOM,
    type_de_tri_NOM_R,
    type_de_tri_AVG,
    type_de_tri_AVG_R,
    type_de_tri_AGE,
    type_de_tri_AGE_R,
    type_de_tri_PRENOM,
    type_de_tri_PRENOM_R
};
typedef struct Global_info_t
{
    int nb_Etudion;
    int nb_module;
    int niveau_de_class;
    float *coifition;
    char **nom_module;

} Global_info_t;
typedef struct Etudiant_t
{
    int id;
    int age;
    int niveau;
    float *notes;
    char nom[MAX_STRING_SIZE];
    char pre_nom[MAX_STRING_SIZE];
} Etudiant_t;
Etudiant_t table_info[MAX_NB_ETUDION];
Global_info_t global_info;
void test();
void temp_Init();
void Save_and_Quit();
int Lire_int(int *result);
int Lire_str(char *str, int N);
int Lire_float(float *result);
int Lire_char(char *result);
int Lire_Choix();
void Lire_Etudion(Etudiant_t *);
Global_info_t Lire_Global_info();
void App_choix(int choix);
int Ajouter_Etudiant(Etudiant_t);
void Afficher_Etudiant_par_ID(int id);
void Afficher_Etudiant_par_Etudiant_valuer(Etudiant_t Etudiant);
Etudiant_t *Recherche_Etudion_par_ID(int id);
void Modifier_Etudian_par_ID(int id);
void Supprimer_Etudian_par_ID(int id);
void Supprimer_tous_Etudiant();
float get_AVG(Etudiant_t Etudian);
int cmp_ID(const void *, const void *);
int cmp_ID_R(const void *, const void *);
int cmp_AGE(const void *, const void *);
int cmp_AGE_R(const void *, const void *);
int cmp_AVG(const void *, const void *);
int cmp_AVG_R(const void *, const void *);
int cmp_NOM(const void *, const void *);
int cmp_NOM_R(const void *, const void *);
int cmp_PRENOM(const void *a, const void *b);
int cmp_PRENOM_R(const void *a, const void *b);
void tri(int);
void free_Etudiant_t(Etudiant_t *);
void free_Global_info(Global_info_t *);
void read_global_info(const char *filename);
void write_global_info(const char *filename);
void read_Etudiant_into_table(const char *filename);
void write_Etudiant_into_table(const char *filename);
void AUTO_remptlir(size_t N);
float generateNote();
void Afficher_all_table_info();
int file_is_empty(const char *filename);
int main()
{
    // init fille
    // Loading info to  table_info && global_info
    temp_Init();
    // test();
    printf("\nglobal_info.nb_Etudion :%d\n", global_info.nb_Etudion);
    int choix;
    do
    {
        choix = Lire_Choix();
        App_choix(choix);

    } while (choix != enum_EXIT); // 12 -> EXIT
    // FREE MEMORY
    // SAVE

    Save_and_Quit();
    return 0;
}
int Lire_int(int *result)
{
    char buffer[256];
    char *endptr;
    long value;

    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
    {
        return 0;
    }

    errno = 0;
    value = strtol(buffer, &endptr, 10);

    if (errno == ERANGE && (value == LONG_MAX || value == LONG_MIN))
    {
        return 0;
    }

    if (endptr == buffer || *endptr != '\n')
    {
        return 0;
    }

    if (value < INT_MIN || value > INT_MAX)
    {
        return 0;
    }

    *result = (int)value;
    return 1;
}
int Lire_str(char *str, int N)
{
    if (str == NULL || N <= 0)
    {
        return 0; // Invalid parameters
    }

    if (fgets(str, N, stdin) == NULL)
    {
        return 0; // End of input or error
    }

    size_t len_str = strlen(str);

    // Remove trailing newline if present
    if (len_str > 0 && str[len_str - 1] == '\n')
    {
        str[len_str - 1] = '\0';
    }
    else
    {
        // Flush the remaining input
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }

    return 1; // Successful input
}
int Lire_float(float *result)
{
    char buffer[256];
    char *endptr;
    double value;

    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
    {
        return 0;
    }

    errno = 0;
    value = strtod(buffer, &endptr);

    if (errno == ERANGE && (value == DBL_MAX || value == -DBL_MAX))
    {
        return 0;
    }

    if (endptr == buffer || *endptr != '\n')
    {
        return 0;
    }

    if (value < -FLT_MAX || value > FLT_MAX)
    {
        return 0;
    }

    *result = (float)value;
    return 1;
}
int Lire_char(char *result)
{
    int ch = getchar();
    if (ch == EOF)
    {
        return 0;
    }

    *result = (char)ch;

    while (ch != '\n' && ch != EOF)
    {
        ch = getchar();
    }

    return 1;
}
int Lire_Choix()
{
    int choix, res;

    printf("saisir -1 AUTO N \n");
    printf("saisir  0  pour sortir and sovgarde \n");
    printf("saisir  1  pour Ajouter un Etudiant    \n");
    printf("saisir  2  pour Ajouter N  Etudiants   \n");
    printf("saisir  3  pour Affichier tout les Etudiant   \n");
    printf("saisir  4  pour Recherche d'un Etudiant par ID  \n");
    printf("saisir  5  pour Supprimer d'un Etudiant par ID  \n");
    printf("saisir  6  pour Supprimer N Etudiant par ID  \n");
    printf("saisir  7  pour Supprimer tout les Etidiant  \n");
    printf("saisir  8  pour Modifier les informatoin d'un Etudiant par ID  \n");
    printf("saisir  9  pour Modifier les informatoin N Etudiant  \n");
    printf("saisir 10  pour Modifier les informatoin globale  \n");
    printf("saisir 11  pour Tri   \n");
    printf("saisir 12  pour cls\n");
    do
    {
        printf("choix :");
        res = Lire_int(&choix);
    } while (res == 0 || choix > 12 || choix < -1);
    return choix;
}
int Lire_tri_Choix()
{

    int choix_de_tri = -1, res;
    printf("saisir  %d pour tri par ID    \n", type_de_tri_ID);
    printf("saisir  %d pour tri par ID rivers     \n", type_de_tri_ID_R);
    printf("saisir  %d pour tri par NOM    \n", type_de_tri_NOM);
    printf("saisir  %d pour tri par NOM rivers     \n", type_de_tri_NOM_R);
    printf("saisir  %d pour tri par AVG    \n", type_de_tri_AVG);
    printf("saisir  %d pour tri par AVG rivers     \n", type_de_tri_AVG_R);
    printf("saisir  %d pour tri par AGE    \n", type_de_tri_AGE);
    printf("saisir  %d pour tri par AGE rivers     \n", type_de_tri_AVG_R);
    printf("saisir  %d pour tri par PRENOM    \n", type_de_tri_PRENOM);
    printf("saisir  %d pour tri par PRENOM rivers     \n", type_de_tri_PRENOM_R);
    do
    {
        printf("entre votre choix : ");
        res = Lire_int(&choix_de_tri);
    } while (res == 0);
    return choix_de_tri;
}
void Lire_Etudion(Etudiant_t *Etudiant)
{

    Etudiant->notes = (float *)malloc(sizeof(float) * global_info.nb_module);
    if (Etudiant->notes == NULL)
    {
        free(Etudiant->notes);
    }

    int res;

    do
    {
        printf("ID :");
        res = Lire_int(&Etudiant->id);
        if (Recherche_Etudion_par_ID(Etudiant->id) != NULL)
        {
            printf("ID deja existe!!!!\n");
        }
    } while (res == 0 || (Etudiant->id < 0) || Recherche_Etudion_par_ID(Etudiant->id) != NULL);
    do
    {
        printf("Name :");
        res = Lire_str(Etudiant->nom, MAX_STRING_SIZE);
    } while (res == 0 || strlen(Etudiant->nom) <= 1);
    do
    {
        printf("Last Name :");
        res = Lire_str(Etudiant->pre_nom, MAX_STRING_SIZE);
    } while (res == 0 || strlen(Etudiant->pre_nom) <= 1);

    Etudiant->niveau = global_info.niveau_de_class;
    do
    {
        printf("Age :");
        res = Lire_int(&Etudiant->age);
    } while (res == 0 || (Etudiant->age < MIN_AGE || Etudiant->age > MAX_AGE));
    for (int i = 0; i < global_info.nb_module; i++)
    {
        do
        {
            printf("Note du %s :", global_info.nom_module[i]);
            res = Lire_float(&Etudiant->notes[i]);
        } while (res == 0 || (Etudiant->notes[i] < MIN_NOTE || Etudiant->notes[i] > MAX_NOTE));
    }
}
Global_info_t Lire_Global_info()
{
    Global_info_t temp_Global_info = {0};
    int len, res;
    do
    {
        printf("Nombre de module  [%d - %d]: ", MIN_NB_MODULE, MAX_NB_MODULE);
        res = Lire_int(&temp_Global_info.nb_module);
    } while (res == 0 || temp_Global_info.nb_module < MIN_NB_MODULE || temp_Global_info.nb_module > MAX_NB_MODULE);

    temp_Global_info.nom_module = (char **)malloc(temp_Global_info.nb_module * sizeof(char *));
    if (temp_Global_info.nom_module == NULL)
    {
        printf("temp_Global_info.nom_module == NULL in Lire_Global_info func \n");
        exit(1);
    }
    do
    {
        printf("Niveau de class :[1-10]:");
        res = Lire_int(&temp_Global_info.niveau_de_class);
    } while (res == 0 || temp_Global_info.niveau_de_class < 1 || temp_Global_info.niveau_de_class > 10);
    temp_Global_info.coifition = (float *)malloc(temp_Global_info.nb_module * sizeof(float));
    if (temp_Global_info.coifition == NULL)
    {
        printf(" temp_Global_info.coifition == NULL in Lire_Global_info func \n");
        exit(1);
    }
    printf("temp_Global_info.nb_module :%d\n", temp_Global_info.nb_module);
    for (int i = 0; i < temp_Global_info.nb_module; i++)
    {
        temp_Global_info.nom_module[i] = (char *)malloc(MAX_STRING_SIZE * sizeof(char));
        if (temp_Global_info.nom_module[i] == NULL)
        {

            printf("temp_Global_info.nom_module[%d] == NULL in Lire_Global_info func\n", i);
            exit(1);
        }
        do
        {
            printf("nom module %d :", i + 1);
            res = Lire_str(temp_Global_info.nom_module[i], MAX_STRING_SIZE);
            len = strlen(temp_Global_info.nom_module[i]);

        } while (res == 0 || len == 0);
        do
        {
            printf("coifiton :");
            res = Lire_float(&temp_Global_info.coifition[i]);
        } while (res == 0 || temp_Global_info.coifition[i] < 0);
    }
    return temp_Global_info;
}
void App_choix(int choix)
{
    Etudiant_t Etudiant = {0};
    Etudiant_t *ptr_Etudiant = NULL;
    int res, choix_de_tri;
    int N, ID;
    char verification;
    switch (choix)
    {
    case enum_AUTO:
        if (global_info.nb_Etudion == MAX_NB_ETUDION)
        {
            printf("il n'y a plus de place pour un autre etudiant \n");
        }
        else
        {

            do
            {
                printf("Entre N [%d-%d]:", 0, MAX_NB_ETUDION - global_info.nb_Etudion);
                res = Lire_int(&N);
            } while (res == 0 || N < 0 || N > MAX_NB_ETUDION - global_info.nb_Etudion);
            AUTO_remptlir((size_t)N);
        }
        break;
    case enum_EXIT:
        break;
    case enum_Ajouter_un_Etudiant:
        if (global_info.nb_Etudion == MAX_NB_ETUDION)
        {
            printf("il n'y a plus de place pour un autre etudiant \n");
        }
        else
        {
            Lire_Etudion(&Etudiant);
            // Afficher_Etudiant_par_Etudiant_valuer(Etudiant);
            if (Ajouter_Etudiant(Etudiant) == 0)
            {
                printf("free_Etudiant_t(&Etudiant)\n");
                free_Etudiant_t(&Etudiant);
            }
        }

        break;

    case enum_Ajouter_N_Etudiant:
        do
        {
            printf("N [%d -%d]:", 0, MAX_NB_ETUDION - global_info.nb_Etudion);

            res = Lire_int(&N);

        } while (N < 0 || N > MAX_NB_ETUDION - global_info.nb_Etudion);

        for (int i = 0; i < N; i++)
        {
            printf("Entre Etudian %d info:\n", i + 1);
            Lire_Etudion(&Etudiant);
            if (Ajouter_Etudiant(Etudiant) == 0)
            {
                printf("free_Etudiant_t(&Etudiant)\n");
                free_Etudiant_t(&Etudiant);
            }
        }

        break;
    case enum_Affichier_tout_les_Etudiant:
        // Afficher_Etudiant();
        Afficher_all_table_info();
        break;
    case enum_Recherche_Etudiant_par_ID:
        do
        {
            printf("Etudiant ID :");
            res = Lire_int(&ID);

        } while (res == 0 || ID < 0);
        ptr_Etudiant = Recherche_Etudion_par_ID(ID);
        if (ptr_Etudiant == NULL)
        {
            printf("Etudiant n'existe pas \n");
        }
        else
        {
            Afficher_Etudiant_par_Etudiant_valuer(*ptr_Etudiant);
        }
        ptr_Etudiant = NULL;

        break;
    case enum_Supprimer_un_Etudiant_par_ID:

        do
        {
            printf("ID :");
            res = Lire_int(&ID);
        } while (res == 0);
        Supprimer_Etudian_par_ID(ID);

        break;
    case enum_Supprimer_N_un_Etudiant_par_ID:
        do
        {
            printf("N :");
            printf("Entre Etudion info:\n");
            res = Lire_int(&N);

        } while (N < 0 || N > MAX_NB_ETUDION - global_info.nb_Etudion);
        for (int i = 0; i < N; i++)
        {
            do
            {
                printf("ID :");
                res = Lire_int(&ID);
            } while (res == 0 || ID < 0);
            Supprimer_Etudian_par_ID(ID);
        }

        break;
    case enum_Supprimer_tout_les_Etidiant:

        Supprimer_tous_Etudiant();
        break;
    case enum_Modifier_un_Etudiant_par_ID:
        do
        {
            printf("ID :");
            res = Lire_int(&ID);
        } while (res == 0);
        Modifier_Etudian_par_ID(ID);
        break;
    case enum_Modifier_N_un_Etudiant:
        do
        {
            printf("N :");
            printf("Entre Etudion info:\n");
            res = Lire_int(&N);

        } while (N < 0 || N > MAX_NB_ETUDION - global_info.nb_Etudion);
        for (int i = 0; i < N; i++)
        {
            do
            {
                printf("ID :");
                res = Lire_int(&ID);
            } while (res == 0);
            Modifier_Etudian_par_ID(ID);
        }

        break;
    case enum_Modifier_les_informatoin_globale:

        printf("Vous devrez supprimer le fichier de donnees des etudiants Y/N :");

        res = Lire_char(&verification);
        if (res != 0 && (verification == 'Y' || verification == 'y'))
        {
            if (remove("Etudion_info.csv") == 0)
            {
                printf("Le fichier Etudion_info.csv a ete supprime avec succes.\n");
            }
            else
            {
                perror("Erreur lors de la suppression du fichier");
            }
            ptr_Etudion_info_CSV = fopen("Etudion_info.csv", "a");
            if (ptr_Etudion_info_CSV == NULL)
            {
                printf("ptr_Etudion_info_CSV == NULL in App_choix func  in csae enum_Modifier_les_informatoin_globale \n");
                exit(1);
            }
            fclose(ptr_Etudion_info_CSV);
            global_info = Lire_Global_info();
            write_global_info("Global_info.csv");
        }

        break;
    case enum_Tri:
        choix_de_tri = Lire_tri_Choix();
        tri(choix_de_tri);
        break;
    case enum_CLS:
        system("cls");
        break;

    default:
        break;
    }
}
void temp_Init()
{
    srand(time(NULL));
    read_global_info("Global_info.csv");
    if (global_info.nb_module == 0 || file_is_empty("Global_info.csv"))
    {
        global_info = Lire_Global_info();
    }
    else
    {
        read_Etudiant_into_table("Etudion_info.csv");
    }
}
void Save_and_Quit()
{
    write_global_info("Global_info.csv");
    write_Etudiant_into_table("Etudion_info.csv");
}
void Afficher_Etudiant_par_ID(int id)
{
    for (int i = 0; i < global_info.nb_Etudion; i++)
    {
        if (id == table_info[i].id)
        {
            printf("%s", "##########################################################################\n");
            printf("ID :%d\n", table_info[i].id);
            printf("NOM :%s\n", table_info[i].nom);
            printf("PRENOM :%s\n", table_info[i].pre_nom);
            printf("AGE :%d\n", table_info[i].age);
            for (int j = 0; j < global_info.nb_module; j++)
            {
                printf("%s : %.2f\n", global_info.nom_module[j], table_info[i].notes[j]);
            }
            printf("%s", "##########################################################################\n");
        }
    }
}
void Afficher_Etudiant_par_Etudiant_valuer(Etudiant_t Etudiant)
{
    printf("##########################################################################\n");

    printf("ID :%d\n", Etudiant.id);
    printf("NOM :%s\n", Etudiant.nom);
    printf("PRENOM :%s\n", Etudiant.pre_nom);
    printf("AGE :%d\n", Etudiant.age);
    for (int j = 0; j < global_info.nb_module; j++)
    {
        printf("%s : %.2f\n", global_info.nom_module[j], Etudiant.notes[j]);
    }
    printf("##########################################################################\n");
}
int Ajouter_Etudiant(Etudiant_t Etudion)
{
    if (global_info.nb_Etudion != MAX_NB_ETUDION)
    {
        printf("global_info.nb_Etudion : %d", global_info.nb_Etudion);
        table_info[global_info.nb_Etudion++] = Etudion;
        return 1;
    }
    else
    {
        printf("Impossible de Ajouter un Etudiant MAX_NB_ETUDION : %d\n", MAX_NB_ETUDION);
        return 0;
    }
}
Etudiant_t *Recherche_Etudion_par_ID(int ID)
{
    for (int i = 0; i < global_info.nb_Etudion; i++)
    {
        if (table_info[i].id == ID)
        {
            return &table_info[i];
        }
    }
    return NULL;
}
void Modifier_Etudian_par_ID(int id)
{
    Etudiant_t temp_Etudion, *ptr_Etudion_a_Modifier = Recherche_Etudion_par_ID(id);

    if (Recherche_Etudion_par_ID(id) == NULL)
    {
        printf("Etudiant n'existe pas \n");
        return;
    }

    printf("olde valus\n");
    Afficher_Etudiant_par_ID(id);
    ptr_Etudion_a_Modifier->id = 0;

    Lire_Etudion(&temp_Etudion);

    free_Etudiant_t(ptr_Etudion_a_Modifier);
    *ptr_Etudion_a_Modifier = temp_Etudion;
}
void Supprimer_Etudian_par_ID(int id)
{
    Etudiant_t *ptr_Etudian_a_Supprimer = Recherche_Etudion_par_ID(id);
    int res;
    char verification;
    if (ptr_Etudian_a_Supprimer == NULL)
    {
        printf("Etdudian avec id : %d n'existe pas !!\n", id);
        return;
    }
    int i = 0;
    while (i < global_info.nb_Etudion && table_info[i].id != ptr_Etudian_a_Supprimer->id)
    {
        i++;
    }
    printf("id :%d \n", ptr_Etudian_a_Supprimer->id);
    printf("nom :%s \n", ptr_Etudian_a_Supprimer->nom);
    printf("prenom :%s \n", ptr_Etudian_a_Supprimer->pre_nom);
    printf("age :%d \n", ptr_Etudian_a_Supprimer->age);
    for (int i = 0; i < global_info.nb_module; i++)
    {
        printf("%s : %.2f\n", global_info.nom_module[i], ptr_Etudian_a_Supprimer->notes[i]);
    }
    do
    {
        printf("Verifai Y/N :");
        res = Lire_char(&verification);
    } while (res == 0 || (verification != 'Y' && verification != 'y' && verification != 'N' && verification != 'n'));
    if (verification == 'N' || verification == 'n')
    {
        return;
    }

    free_Etudiant_t(&table_info[i]); // free notes of the one being removed
    memmove(&table_info[i], &table_info[i + 1], (global_info.nb_Etudion - i - 1) * sizeof(Etudiant_t));
    global_info.nb_Etudion--;
}
void Supprimer_tous_Etudiant()
{
    int res;
    char verification;

    do
    {
        printf("Verifai Y/N\n");
        res = Lire_char(&verification);
    } while (res == 0 || (verification != 'Y' && verification != 'y' && verification != 'N' && verification != 'n'));
    if (verification == 'N' || verification == 'n')
        return;
    printf("global_info.nb_Etudion : %d\n", global_info.nb_Etudion);
    for (int i = 0; i < global_info.nb_Etudion; i++)
    {
        free_Etudiant_t(&table_info[i]);
    }
    global_info.nb_Etudion = 0;
}
float get_AVG(Etudiant_t Etudian)
{
    float AVG = 0;
    float SUM_coifition = 0;
    for (int i = 0; i < global_info.nb_module; i++)
    {
        AVG += Etudian.notes[i] * global_info.coifition[i];
        SUM_coifition += global_info.coifition[i];
    }

    return (SUM_coifition != 0) ? (AVG / SUM_coifition) : 0.0;
}
int cmp_ID(const void *a, const void *b)
{
    return ((Etudiant_t *)a)->id - ((Etudiant_t *)b)->id;
}
int cmp_ID_R(const void *a, const void *b)
{
    return ((Etudiant_t *)b)->id - ((Etudiant_t *)a)->id;
}
int cmp_AGE(const void *a, const void *b)
{
    return ((Etudiant_t *)a)->age - ((Etudiant_t *)b)->age;
}
int cmp_AGE_R(const void *a, const void *b)
{
    return ((Etudiant_t *)b)->age - ((Etudiant_t *)a)->age;
}
int cmp_AVG(const void *a, const void *b)
{
    return (int)(-get_AVG(*((Etudiant_t *)a)) + get_AVG(*((Etudiant_t *)b)));
}
int cmp_AVG_R(const void *a, const void *b)
{
    return (int)(get_AVG(*((Etudiant_t *)a)) - get_AVG(*((Etudiant_t *)b)));
}
int cmp_NOM(const void *a, const void *b)
{
    return strcmp((((Etudiant_t *)a)->nom), (((Etudiant_t *)b)->nom));
}
int cmp_NOM_R(const void *a, const void *b)
{
    return strcmp(((Etudiant_t *)b)->nom, ((Etudiant_t *)a)->nom);
}
int cmp_PRENOM(const void *a, const void *b)
{
    return strcmp((((Etudiant_t *)a)->pre_nom), (((Etudiant_t *)b)->pre_nom));
}
int cmp_PRENOM_R(const void *a, const void *b)
{
    return strcmp(((Etudiant_t *)b)->pre_nom, ((Etudiant_t *)a)->pre_nom);
}
void tri(int _type_de_tri)
{
    switch (_type_de_tri)
    {
    case type_de_tri_ID:
        qsort(table_info, global_info.nb_Etudion, sizeof(Etudiant_t), cmp_ID);
        break;
    case type_de_tri_ID_R:
        qsort(table_info, global_info.nb_Etudion, sizeof(Etudiant_t), cmp_ID_R);
        break;
    case type_de_tri_AGE:
        qsort(table_info, global_info.nb_Etudion, sizeof(Etudiant_t), cmp_AGE);
        break;
    case type_de_tri_AGE_R:
        qsort(table_info, global_info.nb_Etudion, sizeof(Etudiant_t), cmp_AGE_R);
        break;
    case type_de_tri_AVG:
        qsort(table_info, global_info.nb_Etudion, sizeof(Etudiant_t), cmp_AVG);
        break;
    case type_de_tri_AVG_R:
        qsort(table_info, global_info.nb_Etudion, sizeof(Etudiant_t), cmp_AVG_R);
        break;
    case type_de_tri_NOM:
        qsort(table_info, global_info.nb_Etudion, sizeof(Etudiant_t), cmp_NOM);
        break;
    case type_de_tri_NOM_R:
        qsort(table_info, global_info.nb_Etudion, sizeof(Etudiant_t), cmp_NOM_R);
        break;
    case type_de_tri_PRENOM:
        qsort(table_info, global_info.nb_Etudion, sizeof(Etudiant_t), cmp_PRENOM);
        break;
    case type_de_tri_PRENOM_R:
        qsort(table_info, global_info.nb_Etudion, sizeof(Etudiant_t), cmp_PRENOM_R);
        break;
    default:
        break;
    }
}
void free_Etudiant_t(Etudiant_t *ptr_Etudiant)
{
    if (ptr_Etudiant == NULL)
    {
        printf("NULL ptr in free_Etudiant_t func \n");
        return;
    }
    free(ptr_Etudiant->notes);
}
void free_Global_info(Global_info_t *ptr_Global_info)
{
    if (ptr_Global_info == NULL)
    {
        printf("NULL ptr in free_Global_info func\n ");
        return;
    }
    for (int i = 0; i < ptr_Global_info->nb_module; i++)
        free(ptr_Global_info->nom_module[i]);

    free(ptr_Global_info->nom_module);
    free(ptr_Global_info->coifition);
}
void read_global_info(const char *filename)
{
    FILE *f = fopen(filename, "r");
    if (!f)
    {
        perror("fopen");
        return;
    }

    char line[2048]; // large enough for all data
    fgets(line, sizeof(line), f);
    fclose(f);

    char *token = strtok(line, ",");
    if (!token)
        return;
    global_info.nb_Etudion = atoi(token);

    token = strtok(NULL, ",");
    global_info.nb_module = atoi(token);

    token = strtok(NULL, ",");
    global_info.niveau_de_class = atoi(token);

    // Allocate arrays
    global_info.coifition = malloc(global_info.nb_module * sizeof(float));
    global_info.nom_module = malloc(global_info.nb_module * sizeof(char *));

    // Read coifitions
    for (int i = 0; i < global_info.nb_module; i++)
    {
        token = strtok(NULL, ",");
        if (!token)
            break;
        global_info.coifition[i] = atof(token);
    }

    // Read module names
    for (int i = 0; i < global_info.nb_module; i++)
    {
        token = strtok(NULL, ",");
        if (!token)
            break;
        token[strcspn(token, "\n")] = 0; // remove newline if present
        global_info.nom_module[i] = strdup(token);
    }
}
void write_global_info(const char *filename)
{
    FILE *f = fopen(filename, "w");
    if (!f)
    {
        perror("fopen");
        return;
    }

    // Write integers first
    fprintf(f, "%d,%d,%d", global_info.nb_Etudion, global_info.nb_module, global_info.niveau_de_class);

    // Write coifitions
    for (int i = 0; i < global_info.nb_module; i++)
    {
        fprintf(f, ",%f", global_info.coifition[i]);
    }

    // Write module names
    for (int i = 0; i < global_info.nb_module; i++)
    {
        fprintf(f, ",%s", global_info.nom_module[i]);
    }

    fprintf(f, "\n");
    fclose(f);
}
void read_Etudiant_into_table(const char *filename)
{
    ptr_Etudion_info_CSV = fopen(filename, "r");
    if (ptr_Etudion_info_CSV == NULL)
    {
        printf("ptr_Etudion_info_CSV == NULL in read_Etudiant_into_table  func \n");
        return;
    }

    for (int k = 0; k < global_info.nb_Etudion; k++)
    {
        fscanf(ptr_Etudion_info_CSV, "%d,%d,%d", &table_info[k].id, &table_info[k].age, &table_info[k].niveau);

        table_info[k].notes = malloc(global_info.nb_module * sizeof(float));
        for (int j = 0; j < global_info.nb_module; j++)
        {
            fscanf(ptr_Etudion_info_CSV, ",%f", &table_info[k].notes[j]);
        }
        fscanf(ptr_Etudion_info_CSV, ",%19[^,],%19s\n", table_info[k].nom, table_info[k].pre_nom);
    }

    fclose(ptr_Etudion_info_CSV);
}
void write_Etudiant_into_table(const char *filename)
{

    ptr_Etudion_info_CSV = fopen(filename, "w");
    if (ptr_Etudion_info_CSV == NULL)
    {
        printf("Ereur  ptr_Etudion_info_CSV = fopen(filename , \" w \") in  weite_Etudiant_into_tab func \n");
        return;
    }

    for (int i = 0; i < global_info.nb_Etudion; i++)
    {
        fprintf(ptr_Etudion_info_CSV, "%d,%d,%d", table_info[i].id, table_info[i].age, table_info[i].niveau);
        // Write notes
        for (int j = 0; j < global_info.nb_module; j++)
        {

            fprintf(ptr_Etudion_info_CSV, ",%f", table_info[i].notes[j]);
        }
        fprintf(ptr_Etudion_info_CSV, ",%s,%s\n", table_info[i].nom, table_info[i].pre_nom);
    }

    fclose(ptr_Etudion_info_CSV);
}
void AUTO_remptlir(size_t N)
{
    char *name[] = {"Salah eddine", "Amine", "Amina", "Kawter", "Souad", "Zahra", "Ali", "Omar", "Youssef", "Hassan", "Khalid", "Mahmoud", "Ibrahim", "Said", "Tariq", "Nabil", "Samir", "Rashid", "Adel", "Hamza", "Karim", "Fouad", "Amine", "Bilal", "Yassine", "Mostafa"};
    char *last_name[] = {"Al-Fassi", "Benali", "Mansouri", "Chakir", "Haddad",
                         "Abbasi", "Khalili", "Zerouali", "Omari", "Darwish",
                         "Salimi", "Toumi", "Ghannam", "Rifai", "Barhoumi",
                         "Jalloul", "Sabri", "Ammar", "Nouiri", "Qassimi", "Barri"};
    int name_len = sizeof(name) / sizeof(name[0]);
    int last_name_len = sizeof(last_name) / sizeof(last_name[0]);
    int name_index = 0, last_name_index = 0;

    // printf("name_len :%d\n", name_len);
    // printf("last_name_len :%d \n", last_name_len);
    for (int i = 0; i < (int)N; i++)
    {

        name_index = rand() % name_len;
        last_name_index = rand() % last_name_len;
        table_info[global_info.nb_Etudion].age = MIN_AGE + rand() % (MAX_AGE - MIN_AGE + 1);
        table_info[global_info.nb_Etudion].id = rand() % 9999;
        while (Recherche_Etudion_par_ID(table_info[global_info.nb_Etudion].id) != NULL)
        {
            table_info[global_info.nb_Etudion].id++;
            if (table_info[global_info.nb_Etudion].id < MIN_ID || table_info[global_info.nb_Etudion].id > MAX_ID)
            {
                table_info[global_info.nb_Etudion].id = 0;
            }
        }
        table_info[global_info.nb_Etudion].niveau = global_info.niveau_de_class;
        strcpy(table_info[global_info.nb_Etudion].nom, name[name_index]);
        strcpy(table_info[global_info.nb_Etudion].pre_nom, last_name[last_name_index]);
        table_info[global_info.nb_Etudion].notes = (float *)malloc(global_info.nb_module * sizeof(float));
        if (table_info[global_info.nb_Etudion].notes == NULL)
        {
            printf("table_info[global_info.nb_Etudion].notes == NULL in AUTO_remptlir func \n ");
        }
        for (int k = 0; k < global_info.nb_module; k++)
        {
            table_info[global_info.nb_Etudion].notes[k] = generateNote();
        }
        global_info.nb_Etudion++;
    }
}
float generateNote()
{
    int r = rand() % 100; // random nb [0 , 99]

    if (r < 10)
    {
        //%10  pour 0.0 - 7.0
        return (float)rand() / RAND_MAX * 7.0;
    }
    else if (r < 90)
    {
        // %80 pour 7.1 - 17
        return 7.1 + (float)rand() / RAND_MAX * 10.0;
    }
    else
    {
        // %10  17 - 20
        return 17.0 + (float)rand() / RAND_MAX * 3.0;
    }
}
void Afficher_all_table_info()
{
    if (global_info.nb_Etudion == 0)
    {
        printf("Empty Table\n");
        return;
    }

    printf("\n========================================== LISTE DES ETUDIANTS ==========================================\n");

    printf("%-5s | %-15s | %-15s | %-5s | %-6s",
           "ID", "Nom", "Prenom", "Age", "Niveau");

    for (int m = 0; m < global_info.nb_module; m++)
        printf(" | %-8s", global_info.nom_module[m]);

    printf("\n---------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < global_info.nb_Etudion; i++)
    {
        printf("%-5d | %-15s | %-15s | %-5d | %-6d",
               table_info[i].id,
               table_info[i].nom,
               table_info[i].pre_nom,
               table_info[i].age,
               table_info[i].niveau);

        for (int m = 0; m < global_info.nb_module; m++)
            printf(" | %-8.2f", table_info[i].notes[m]);

        printf("\n");
    }

    printf("\n=========================================================================================================\n");
}
int file_is_empty(const char *filename)
{
    FILE *f = fopen(filename, "r");
    if (!f)
    {
        perror("fopen");
        exit(1);
    }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fclose(f);

    if (size == 0)
        return 1;
    else
        return 0;
}
void test()
{
    pass;
}