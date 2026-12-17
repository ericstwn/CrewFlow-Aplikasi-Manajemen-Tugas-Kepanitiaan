#ifndef QUEUE_H
#define QUEUE_H

#include "data.h"

void initQueue(Queue &q);
bool isEmptyQueue(const Queue &q);
bool sudahAdaDiQueue(const Queue &q, int idTugas);

bool enqueue(Queue &q, const Tugas &data);
bool dequeue(Queue &q, Tugas &hasil);
bool peekQueue(const Queue &q, Tugas &hasil);

bool hapusDariQueue(Queue &q, int idTugas);
bool perbaruiDiQueue(Queue &q, const Tugas &data);
void kosongkanQueue(Queue &q);
void tampilkanQueue(const Queue &q);

#endif
