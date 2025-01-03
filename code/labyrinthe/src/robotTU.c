#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include "queue.h"
#include "labyrinth.h"

void test_QUEUE_createQueue() { // création d'une file et verification qu'elle est vide
    Queue* queue = QUEUE_createQueue();
    CU_ASSERT_PTR_NOT_NULL(queue);
    CU_ASSERT_TRUE(QUEUE_isEmpty(queue));
    CU_ASSERT_EQUAL(QUEUE_queueSize(queue), 0);
    QUEUE_destroyQueue(queue);
}

void test_QUEUE_enqueue() {
    Queue* queue = QUEUE_createQueue();
    int* data1 = malloc(sizeof(int));
    *data1 = 1;
    CU_ASSERT_EQUAL(QUEUE_enqueue(queue, data1), 0); // ajout d'un élément en bout de file
    CU_ASSERT_EQUAL(QUEUE_queueSize(queue), 1);
    CU_ASSERT_FALSE(QUEUE_isEmpty(queue)); // verification de la taille
    
    int* data2 = malloc(sizeof(int));
    *data2 = 2;
    CU_ASSERT_EQUAL(QUEUE_enqueue(queue, data2), 0); // ajout d'un deuxième élément
    CU_ASSERT_EQUAL(QUEUE_queueSize(queue), 2);
    
    CU_ASSERT_EQUAL(*(int*)QUEUE_dequeue(queue), 1); // vérification de l'ordre 
    CU_ASSERT_EQUAL(*(int*)QUEUE_dequeue(queue), 2);
    
    QUEUE_destroyQueue(queue);
}

void test_QUEUE_dequeue() {
    Queue* queue = QUEUE_createQueue();
    CU_ASSERT_PTR_NULL(QUEUE_dequeue(queue)); // vérifie qu'on ne peut pas retirer un élément d'une file vide 

    int* data1 = malloc(sizeof(int));
    *data1 = 1;
    QUEUE_enqueue(queue, data1);
    
    CU_ASSERT_EQUAL(*(int*)QUEUE_dequeue(queue), 1);
    CU_ASSERT_TRUE(QUEUE_isEmpty(queue));
    
    QUEUE_destroyQueue(queue);
}

void test_QUEUE_destroyQueue() { // test suppression d'une file
    Queue* queue = QUEUE_createQueue();
    int* data1 = malloc(sizeof(int));
    *data1 = 1;
    QUEUE_enqueue(queue, data1);
    QUEUE_destroyQueue(queue);
}

void test_LABYRINTH_labyrinth() { // crée un labyrinthe et vérifie ses paramètres 
    Labyrinth* laby = LABYRINTH_labyrinth(5, 5, 0, 24);
    CU_ASSERT_PTR_NOT_NULL(laby);
    CU_ASSERT_EQUAL(LABYRINTH_width(laby), 5);
    CU_ASSERT_EQUAL(LABYRINTH_height(laby), 5);
    CU_ASSERT_EQUAL(LABYRINTH_entryCell(laby), 0);
    CU_ASSERT_EQUAL(LABYRINTH_exitCell(laby), 24);
    CU_ASSERT_PTR_NULL(laby->accessibleCells);
    CU_ASSERT_EQUAL(laby->numAccessibleCells, 0);
    
    free(laby);
}

void test_LABYRINTH_breakWall() {  // crée un labyrinthe puis le modifie avec casserMur et vérifie que les nouvelles cases sont bien accessibles 
    Labyrinth* laby = LABYRINTH_labyrinth(5, 5, 0, 24);
    CU_ASSERT_PTR_NOT_NULL(laby);
    
    CU_ASSERT_PTR_EQUAL(LABYRINTH_breakWall(laby, 0, 1), laby);
    CU_ASSERT_EQUAL(laby->numAccessibleCells, 2);
    CU_ASSERT_EQUAL(laby->accessibleCells[0], 0);
    CU_ASSERT_EQUAL(laby->accessibleCells[1], 1);
    
    CU_ASSERT_PTR_EQUAL(LABYRINTH_breakWall(laby, 0, 0), laby);
    CU_ASSERT_EQUAL(laby->numAccessibleCells, 2);
    free(laby->accessibleCells);
    free(laby);
}

void test_LABYRINTH_accessibleCells() { // casse des murs puis vérifie que de nouvelles cases sont accessibles 
    Labyrinth* laby = LABYRINTH_labyrinth(5, 5, 0, 24);
    CU_ASSERT_PTR_NOT_NULL(laby);
    
    LABYRINTH_breakWall(laby, 0, 1);
    LABYRINTH_breakWall(laby, 1, 2);

    size_t numAccessibleCells;
    unsigned int* accessibleCells = LABYRINTH_accessibleCells(laby, 1, &numAccessibleCells);
    
    CU_ASSERT_EQUAL(numAccessibleCells, 2);
    CU_ASSERT_EQUAL(accessibleCells[0], 0);
    CU_ASSERT_EQUAL(accessibleCells[1], 2);
    
    free(accessibleCells);
    free(laby->accessibleCells);
    free(laby);
}

void test_LABYRINTH_generateLabyrinthe() { // test de géneration du labyrinthe avec de nouvelles connexions 
    Queue* connectionQueue = QUEUE_createQueue();
    Connection* conn1 = malloc(sizeof(Connection));
    conn1->cell1 = 0;
    conn1->cell2 = 1;
    QUEUE_enqueue(connectionQueue, conn1);

    Connection* conn2 = malloc(sizeof(Connection));
    conn2->cell1 = 1;
    conn2->cell2 = 2;
    QUEUE_enqueue(connectionQueue, conn2);

    Labyrinth* laby = LABYRINTH_generateLabyrinthe(5, 5, 0, 24, connectionQueue);
    CU_ASSERT_PTR_NOT_NULL(laby);
    CU_ASSERT_EQUAL(laby->numAccessibleCells, 4); 

    free(laby->accessibleCells);
    free(laby);
    QUEUE_destroyQueue(connectionQueue);
}


int main() {
    CU_initialize_registry();
    CU_pSuite suite = CU_add_suite("Queue Suite", NULL, NULL);
        CU_pSuite labyrinthSuite = CU_add_suite("Labyrinth Suite", NULL, NULL);
    
    CU_add_test(suite, "test ceration d'une file vide", test_QUEUE_createQueue);
    CU_add_test(suite, "test enfiler", test_QUEUE_enqueue);
    CU_add_test(suite, "test défiler", test_QUEUE_dequeue);
    CU_add_test(suite, "test supprimer file", test_QUEUE_destroyQueue);
    
    CU_add_test(labyrinthSuite, "test creation d'un labyrinthe", test_LABYRINTH_labyrinth);
    CU_add_test(labyrinthSuite, "test casser mur", test_LABYRINTH_breakWall);
    CU_add_test(labyrinthSuite, "test cases accessibles", test_LABYRINTH_accessibleCells);
    CU_add_test(labyrinthSuite, "test generer labyrinthe", test_LABYRINTH_generateLabyrinthe);

    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();
    CU_cleanup_registry();
    return 0;
}

