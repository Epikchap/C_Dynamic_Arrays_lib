#ifndef DynamicArray_H

#define DynamicArray_H
/*

EXAMPLE CODE


DynamicArray intArr;

int main()
{
	DYNAMICARR_InitDynamicArray(5, sizeof(int), "integers", &intArr);

	for(int i = 0; i < intArr.CurrentSize; i++)
	{
		*(int*)DYNAMICARR_GetPtrAtIndex(i, &intArr) = i;
	}

	for(int i = 0; i < intArr.CurrentSize; i++)
	{
		printf("number: %d \n", *(int*)DYNAMICARR_GetPtrAtIndex(i, &intArr));

	}
	DYNAMICARR_DestructArray(&intArr);
	getchar();




	return 5;
}


   */
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>

typedef struct 
{
size_t ObjectSize; //oi you probably should not edit this
size_t CurrentSize;
void* ArrayData;
const char* DataTypeIdentifier;//DataTypeIdentifier is purely so that you as a programmer can know what to cast ArrayData to.
}DynamicArray; //Make sure to Initialize! And delete!



static inline void DYNAMICARR_DestructArray(DynamicArray* obj) //required whenever a Dynamic Array goes out of scope
{
	free(obj->ArrayData);
	obj->ArrayData = NULL;
	obj->CurrentSize = 0;
}

static inline void DYNAMICARR_InitDynamicArray(const size_t StartingSize, const size_t SizePerObject, const char* DataName, DynamicArray* array  )
{

	array->ArrayData = calloc(StartingSize, SizePerObject);
	if(array->ArrayData != NULL)
	{
		array->CurrentSize = StartingSize;
		array->ObjectSize = SizePerObject;
		array->DataTypeIdentifier = DataName;
	}
	else
	{

		fprintf(stderr,"Dynamic Array's Initialization failed. Thats pretty bad!");
		getchar();
		exit(6);
	}
}

static inline void DYNAMICARR_SetSizeOfDynamicArray(size_t NewSize, DynamicArray* obj)
{
	int OldSize = obj->CurrentSize;
	bool SizeIncrease = NewSize > OldSize;
	obj->ArrayData = realloc(obj->ArrayData, obj->ObjectSize * NewSize);
	if(obj->ArrayData == NULL)
	{
	
		fprintf(stderr, "Dynamic Array's size change failed. Thats pretty bad!");
		getchar();

		exit(6);

	}
	if(SizeIncrease)
	{//set new memory to 0, initializing it.
	memset((uint8_t*)obj->ArrayData + (OldSize * obj->ObjectSize), 0, (NewSize - OldSize) * obj->ObjectSize );


	}
}
static inline void* DYNAMICARR_GetPtrAtIndex(const size_t index, DynamicArray* array)// access data like this: *(datatype*). For pointers, add a second * like this: *(datatype**)
{
	if(index < array->CurrentSize )
	{

	return ( ((uint8_t*)array->ArrayData) + (array->ObjectSize * index));//haha funny pointer magic
	}
	else
	{
		fprintf(stderr, "CRINGE ALERT: TRIED TO ACCESS POINTER OUTSIDE OF SIZE IN '%s' DYNAMIC ARRAY", array->DataTypeIdentifier);
		getchar();
		exit(6);
	}

}


#endif 
