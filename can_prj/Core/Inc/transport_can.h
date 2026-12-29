#ifndef TRANSPORT_CAN_H
#define TRANSPORT_CAN_H

#include "main.h"
#include "transport.h"


/// @brief starts can & fills transport handle
void transport_can_init(transport_t *t, CAN_HandleTypeDef *hcan);

#endif // TRANSPORT_CAN_H