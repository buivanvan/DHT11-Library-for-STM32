#include "dht11.h"

int main()
{
  // create to save port and pin of Data Pin
  DHT11_Handle_t dht11;
  // create struct to read data
  DHT11_Data_t data;

  // Init with port and pin wire to Data pin
  // example: Data <-> PE0
  DHT11_Init(&dht11, GPIOE, 0);

  while(1)
  {
    // Read data from DHT11
    DHT11_Read(&dht11, &data_s);
  }
}
