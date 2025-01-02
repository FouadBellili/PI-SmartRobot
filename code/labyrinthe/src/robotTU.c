#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include "generateOrders.h"
#include "queue.h"

void test_QUEUE_createQueue() {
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
    CU_ASSERT_EQUAL(QUEUE_enqueue(queue, data1), 0);
    CU_ASSERT_EQUAL(QUEUE_queueSize(queue), 1);
    CU_ASSERT_FALSE(QUEUE_isEmpty(queue));
    
    int* data2 = malloc(sizeof(int));
    *data2 = 2;
    CU_ASSERT_EQUAL(QUEUE_enqueue(queue, data2), 0);
    CU_ASSERT_EQUAL(QUEUE_queueSize(queue), 2);
    
    CU_ASSERT_EQUAL(*(int*)QUEUE_dequeue(queue), 1);
    CU_ASSERT_EQUAL(*(int*)QUEUE_dequeue(queue), 2);
    
    QUEUE_destroyQueue(queue);
}

void test_QUEUE_dequeue() {
    Queue* queue = QUEUE_createQueue();
    CU_ASSERT_PTR_NULL(QUEUE_dequeue(queue)); 

    int* data1 = malloc(sizeof(int));
    *data1 = 1;
    QUEUE_enqueue(queue, data1);
    
    CU_ASSERT_EQUAL(*(int*)QUEUE_dequeue(queue), 1);
    CU_ASSERT_TRUE(QUEUE_isEmpty(queue));
    
    QUEUE_destroyQueue(queue);
}

void test_QUEUE_destroyQueue() {
    Queue* queue = QUEUE_createQueue();
    int* data1 = malloc(sizeof(int));
    *data1 = 1;
    QUEUE_enqueue(queue, data1);
    QUEUE_destroyQueue(queue);
}

void test_QUEUE_reverseQueue() {
    Queue* queue = QUEUE_createQueue();
    int* data1 = malloc(sizeof(int));
    *data1 = 1;
    int* data2 = malloc(sizeof(int));
    *data2 = 2;

    QUEUE_enqueue(queue, data1);
    QUEUE_enqueue(queue, data2);

    Queue* reversedQueue = reverseQueue(queue);
    
    CU_ASSERT_EQUAL(*(int*)QUEUE_dequeue(reversedQueue), 2); 
    CU_ASSERT_EQUAL(*(int*)QUEUE_dequeue(reversedQueue), 1);
    CU_ASSERT_TRUE(QUEUE_isEmpty(reversedQueue));

    QUEUE_destroyQueue(reversedQueue);
    QUEUE_destroyQueue(queue);
}

int main() {
    CU_initialize_registry();
    CU_pSuite suite = CU_add_suite("Queue Suite", NULL, NULL);
    
    CU_add_test(suite, "test_QUEUE_createQueue", test_QUEUE_createQueue);
    CU_add_test(suite, "test_QUEUE_enqueue", test_QUEUE_enqueue);
    CU_add_test(suite, "test_QUEUE_dequeue", test_QUEUE_dequeue);
    CU_add_test(suite, "test_QUEUE_destroyQueue", test_QUEUE_destroyQueue);
    CU_add_test(suite, "test_QUEUE_reverseQueue", test_QUEUE_reverseQueue);

    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();
    CU_cleanup_registry();
    return 0;
}

