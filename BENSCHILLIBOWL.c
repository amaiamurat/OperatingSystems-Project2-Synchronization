// Amaia Murat 004002220

#include "BENSCHILLIBOWL.h"

#include <assert.h>
#include <stdlib.h>
#include <time.h>

bool IsEmpty(BENSCHILLIBOWL* bcb);
bool IsFull(BENSCHILLIBOWL* bcb);
void AddOrderToBack(Order **orders, Order *order);

MenuItem BENSCHILLIBOWLMenu[] = { 
    "BensChilli", 
    "BensHalfSmoke", 
    "BensHotDog", 
    "BensChilliCheeseFries", 
    "BensShake",
    "BensHotCakes",
    "BensCake",
    "BensHamburger",
    "BensVeggieBurger",
    "BensOnionRings",
};
int BENSCHILLIBOWLMenuLength = 10;

/* Select a random item from the Menu and return it */
MenuItem PickRandomMenuItem() {

  // Generate a random index within the menu AddOrder
  int menu_index = rand() % BENSCHILLIBOWLMenuLength;

  // Return the menu item at the randomly selected index
    return BENSCHILLIBOWLMenu[menu_index];

}

/* Allocate memory for the Restaurant, then create the mutex and condition variables needed to instantiate the Restaurant */

BENSCHILLIBOWL* OpenRestaurant(int max_size, int expected_num_orders) {

  BENSCHILLIBOWL *bcb = malloc(sizeof(BENSCHILLIBOWL));

  if (bcb == NULL){
    return NULL;
  }

  // Init the restaurant's queue and order counters

  bcb->orders = NULL;
  bcb->current_size = 0;
  bcb->max_size = max_size;
  bcb->next_order_number = 0;
  bcb->orders_handled = 0;
  bcb->expected_num_orders = expected_num_orders;

  // Init the mutex

  if (pthread_mutex_init(&bcb->mutex, NULL) !=0){

    free(bcb);
    return NULL;

  }

  // Init the condition var used when the restaurant can accept orders

  if (pthread_cond_init(&bcb->can_add_orders, NULL) != 0){

    pthread_mutex_destroy(&bcb->mutex);
    free(bcb);
    return NULL;

  }

  if (pthread_cond_init(&bcb->can_get_orders, NULL) != 0){

    pthread_cond_destroy(&bcb->can_add_orders);
    pthread_mutex_destroy(&bcb->mutex);
    free(bcb);
    return NULL;

  }

    srand((unsigned int)time(NULL));
    printf("Restaurant is open!\n");
    return bcb;
}

/* check that the number of orders received is equal to the number handled (ie.fullfilled). Remember to deallocate your resources */

void CloseRestaurant(BENSCHILLIBOWL* bcb) {

  // Lock the restaurant before checking its final state
  pthread_mutex_lock(&bcb->mutex);

  // Verify that every order was submitted and fulfilled

  assert(bcb->next_order_number == bcb->expected_num_orders);
  assert(bcb->orders_handled == bcb->expected_num_orders);

  // Make sure no orders remain in the queue
  assert(IsEmpty(bcb));

  // Release the mutex before destroying the synchronization objs
  pthread_mutex_unlock(&bcb->mutex);

  // Destroy both condition vars and the mutex

  pthread_cond_destroy(&bcb->can_add_orders);
  pthread_cond_destroy(&bcb->can_get_orders);
  pthread_mutex_destroy(&bcb->mutex);

  // Free the mem allocated for the restaurant
  free(bcb);

  printf("Restaurant is closed!\n");
}

/* add an order to the back of queue */
int AddOrder(BENSCHILLIBOWL* bcb, Order* order) {

  // Lock the restaurant before modifying the order queue
  pthread_mutex_lock(&bcb->mutex);

  // Wait while the restaurant is full
  
  while (IsFull(bcb)){
    pthread_cond_wait(&bcb->can_add_orders, &bcb->mutex);
  }

  // Assign the next order num to the new order
  
  bcb->next_order_number++;
  order->order_number = bcb->next_order_number;

  AddOrderToBack(&bcb->orders, order);

  // Update the curr number of orders 
  bcb->current_size++;

  // Tell a cook that an order is available
  pthread_cond_signal(&bcb->can_get_orders);

  // Save the assigned order num before releasing the mutex
  int order_number = order->order_number;

  // Unlock the restaurant after modifying the queue
  pthread_mutex_unlock(&bcb->mutex);

  // Return the assigned order num
  return order_number;
}

/* remove an order from the queue */
Order *GetOrder(BENSCHILLIBOWL* bcb) {
    
  // Lock the restaurant before accessing the order queue
  pthread_mutex_lock(&bcb->mutex);

  while (IsEmpty(bcb) && bcb->next_order_number < bcb->expected_num_orders){
    pthread_cond_wait(&bcb->can_get_orders, &bcb->mutex);
  }

  // If the queue is empty, there are no order for the cook to fulfill

  if (IsEmpty(bcb)) {

    // Tell the other cooks that no more orders are available

    pthread_cond_broadcast(&bcb->can_get_orders);
    pthread_mutex_unlock(&bcb->mutex);

    return NULL;

  }

  // Retrieve first order in queue
  Order *order = bcb->orders;

  // Move the queue's front pointer to the next order
  bcb->orders = order->next;

  // Remove the retrieved order from the queue
  order->next = NULL;

  // Decrease the num of orders in the restaurant
  bcb->current_size--;

  // Update num of order that cooks have
  bcb->orders_handled++;

  // Tell a waiting customer that space is available
  pthread_cond_signal(&bcb->can_add_orders);

  if (IsEmpty(bcb) && bcb->next_order_number == bcb->expected_num_orders){
    pthread_cond_broadcast(&bcb->can_get_orders);
  }

  // Release the mutex after updating the queue
  pthread_mutex_unlock(&bcb->mutex);

  // Return the retrieved order to the cook
  return order;

}

// Optional helper functions (you can implement if you think they would be useful)
bool IsEmpty(BENSCHILLIBOWL* bcb) {
  return bcb->current_size == 0;
}

bool IsFull(BENSCHILLIBOWL* bcb) {
  return bcb->current_size >= bcb->max_size;
}

/* this methods adds order to rear of queue */
void AddOrderToBack(Order **orders, Order *order) {

  // Make sure the new order doesn't point to another other
  order->next = NULL;

  if (*orders == NULL){
    *orders = order;
  }

  else {

    // Start at the front of the queue
    Order *current = *orders;

    // Traverse the queue until the last order is reached

    while (current->next != NULL){
      current = current->next;
    }

    current->next = order;
  }
}

