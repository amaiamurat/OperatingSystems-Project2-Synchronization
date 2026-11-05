// Amaia Murat 004002220

#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

#include "BENSCHILLIBOWL.h"

// Feel free to play with these numbers! This is a great way to
// test your implementation.
#define BENSCHILLIBOWL_SIZE 100
#define NUM_CUSTOMERS 90
#define NUM_COOKS 10
#define ORDERS_PER_CUSTOMER 3
#define EXPECTED_NUM_ORDERS NUM_CUSTOMERS * ORDERS_PER_CUSTOMER

// Global variable for the restaurant.
BENSCHILLIBOWL *bcb;

/**
 * Thread funtion that represents a customer. A customer should:
 *  - allocate space (memory) for an order.
 *  - select a menu item.
 *  - populate the order with their menu item and their customer ID.
 *  - add their order to the restaurant.
 */
void* BENSCHILLIBOWLCustomer(void* tid) {
    int customer_id = (int)(long) tid;

    // Each customer places the required num of orders

    for (int i = 0; i < ORDERS_PER_CUSTOMER; i++){

      // Allocate memory to store one order

      Order *order = malloc(sizeof(Order));

      // Check if malloc was successful

      if (order == NULL){

        printf("Customer #%d: Failed to allocate order\n", customer_id);
        return NULL;

      }

      // Randomly select a menu item for the customer's order
      order->menu_item = PickRandomMenuItem();

      // Store the customer ID for the order
      order->customer_id = customer_id;

      // Init the order number
      order->order_number = 0;

      // Init the next pointer for the queue
      order->next = NULL;

      // Submit the completed order to the restaurant
      // AddOrder handles the synchronization if the restaurant is full 
      AddOrder(bcb, order);

    }
	return NULL;
}

/**
 * Thread function that represents a cook in the restaurant. A cook should:
 *  - get an order from the restaurant.
 *  - if the order is valid, it should fulfill the order, and then
 *    free the space taken by the order.
 * The cook should take orders from the restaurants until it does not
 * receive an order.
 */
void* BENSCHILLIBOWLCook(void* tid) {
    int cook_id = (int)(long) tid;
	int orders_fulfilled = 0;

  // Store the order retrieved from the restaurant
  Order *order;

  // Retrieve orders until GetOrder returns NULL

  while ((order = GetOrder(bcb)) != NULL){
    printf("Cook #%d fulfilled order #%d for Customer #%d: %s\n", cook_id, order->order_number, order->customer_id, order->menu_item);

    // Update the cook's completed order count
    orders_fulfilled++;

    // Free mem allocated for the completed order
    free(order);
  }

	printf("Cook #%d fulfilled %d orders\n", cook_id, orders_fulfilled);
	return NULL;

}

/**
 * Runs when the program begins executing. This program should:
 *  - open the restaurant
 *  - create customers and cooks
 *  - wait for all customers and cooks to be done
 *  - close the restaurant.
 */
int main() {

  pthread_t customers[NUM_CUSTOMERS];
  pthread_t cooks[NUM_COOKS];

  bcb = OpenRestaurant(BENSCHILLIBOWL_SIZE, EXPECTED_NUM_ORDERS);

  // Check whether the restaurant was successfully created

  if (bcb == NULL){

    printf("Failed to open restaurant\n");
    return 1;
  }

  // Create a seperate thread for each customer

  for (int i = 0; i < NUM_CUSTOMERS; i++){

    // Pass the customer's id to its thread

    if (pthread_create(&customers[i], NULL, BENSCHILLIBOWLCustomer, (void *)(long)i) != 0){

      // If a customer thread can't be created, stop
      
      printf("Failed to create customer thread\n");
      return 1;

    }
  }

  // Created a seperate thread for each cook

  for (int i = 0; i < NUM_COOKS; i++){

    // Pass the cook's ID to its thread

    if (pthread_create(&cooks[i], NULL, BENSCHILLIBOWLCook, (void *)(long)i) != 0){

      // If a cook thread can't be created, stop

      printf("Failed to create cook thread\n");
      return 1;
    }
  }

  // Wait for every customer to finish submitting their orders
  
  for (int i = 0; i < NUM_CUSTOMERS; i++){
    pthread_join(customers[i], NULL);
  }

  // Wait for every cook to finish fulfilling available orders

  for (int i = 0; i < NUM_COOKS; i++){
    pthread_join(cooks[i], NULL);
  }

  // Close the restaurant after all customer and cook threads finish
  
  CloseRestaurant(bcb);
  return 0;
}