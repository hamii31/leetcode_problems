


typedef struct {
    int arr[1000];
    int count;
} FrontMiddleBackQueue;


FrontMiddleBackQueue* frontMiddleBackQueueCreate() {
    FrontMiddleBackQueue* obj = malloc(sizeof(FrontMiddleBackQueue));
    obj->count = 0;
    return obj;
}

void frontMiddleBackQueuePushFront(FrontMiddleBackQueue* obj, int val) {
    for (int i = obj->count - 1; i >= 0; i--) {
        obj->arr[i + 1] = obj->arr[i];
    }
    obj->arr[0] = val;
    obj->count++;
}

void frontMiddleBackQueuePushMiddle(FrontMiddleBackQueue* obj, int val) {
    for (int i = obj->count - 1; i >= obj->count / 2; i--) {
        obj->arr[i + 1] = obj->arr[i];
    }
    obj->arr[obj->count / 2] = val;
    obj->count++;
}

void frontMiddleBackQueuePushBack(FrontMiddleBackQueue* obj, int val) {
    obj->arr[obj->count] = val;
    obj->count++;
}

int frontMiddleBackQueuePopFront(FrontMiddleBackQueue* obj) {
    if (obj->count == 0) {
        return -1;
    }

    int val = obj->arr[0];

    for (int i = 1; i < obj->count; i++) {
        obj->arr[i - 1] = obj->arr[i];
    }

    obj->count--;
    return val;
}

int frontMiddleBackQueuePopMiddle(FrontMiddleBackQueue* obj) {
    if (obj->count == 0) {
        return -1;
    }
    int val = obj->arr[(obj->count - 1) / 2];

    for (int i = (obj->count + 1) / 2; i < obj->count; i++) {
        obj->arr[i - 1] = obj->arr[i];
    }

    obj->count--;
    return val;
}

int frontMiddleBackQueuePopBack(FrontMiddleBackQueue* obj) {
    if (obj->count == 0) {
        return -1;
    }

    int val = obj->arr[obj->count - 1];
    obj->count--;

    return val;
}

void frontMiddleBackQueueFree(FrontMiddleBackQueue* obj) {
    free(obj);
}

/**
 * Your FrontMiddleBackQueue struct will be instantiated and called as such:
 * FrontMiddleBackQueue* obj = frontMiddleBackQueueCreate();
 * frontMiddleBackQueuePushFront(obj, val);
 
 * frontMiddleBackQueuePushMiddle(obj, val);
 
 * frontMiddleBackQueuePushBack(obj, val);
 
 * int param_4 = frontMiddleBackQueuePopFront(obj);
 
 * int param_5 = frontMiddleBackQueuePopMiddle(obj);
 
 * int param_6 = frontMiddleBackQueuePopBack(obj);
 
 * frontMiddleBackQueueFree(obj);
*/
