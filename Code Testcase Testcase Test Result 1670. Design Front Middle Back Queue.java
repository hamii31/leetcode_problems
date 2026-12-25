import java.util.ArrayList;

class FrontMiddleBackQueue {
    ArrayList<Object> queue = new ArrayList<>();
    
    public void pushFront(int val) {
        queue.add(0, val);
    }
    
    public void pushMiddle(int val) {
        queue.add(queue.size() / 2, val);
    }
    
    public void pushBack(int val) {
        queue.add(queue.size(), val);
    }
    
    public int popFront() {
        if (queue.isEmpty()) return -1;
        int val = (int) queue.get(0);
        queue.remove(0);
        return val;
    }
    
    public int popMiddle() {
        if (queue.isEmpty()) return -1;
        int val = (int) queue.get((queue.size() - 1) / 2);
        queue.remove((queue.size() - 1) / 2);
        return val;
    }
    
    public int popBack() {
        if (queue.isEmpty()) return -1;
        int val = (int) queue.get(queue.size() - 1);
        queue.remove(queue.size() - 1);
        return val;
    }
}

/**
 * Your FrontMiddleBackQueue object will be instantiated and called as such:
 * FrontMiddleBackQueue obj = new FrontMiddleBackQueue();
 * obj.pushFront(val);
 * obj.pushMiddle(val);
 * obj.pushBack(val);
 * int param_4 = obj.popFront();
 * int param_5 = obj.popMiddle();
 * int param_6 = obj.popBack();
 */
