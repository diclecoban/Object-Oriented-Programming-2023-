
package Homework3;

public class JavaVector implements JavaContainer {

    private Object[] elements;
    private int size;

    public JavaVector() {
        this.elements = new Object[10];
        this.size = 0;
    }

    // Other constructors if needed

    @Override
    public void add(Object element) {
        // Implement add logic
    }

    @Override
    public void remove(Object element) {
        // Implement remove logic
    }

    @Override
    public int size() {
        // Implement size logic
        return 0;
    }

    @Override
    public Iterator getIterator() {
        // Implement iterator logic
        return null;
    }

    @Override
    public String toString() {
        // Implement toString
        return null;
    }

    @Override
    public boolean equals(Object obj) {
        // Implement equals
        return false;
    }
}

/*public class JavaVector<T> implements JavaContainer<T>{

    public JavaVector(){
        this.elements = new T[10];
        this.size = 10;

    }
    @Override
    public void add(T element) {
        // check if the element has exists in the array then if it exist display an error message.
        // then check if the size is okay to add new element if its not update the size of the array.
        // add the new element into the updated array.
    }

    @Override
    public void remove(T element){
        //check if the element has exists in the array if its true remove the element 
        // from the array and resize the array
    }
    public int getSize(){
        return size;
    }
    public boolean hasNext(T element){
        return true;
    }
    private int size=0;
    private array[] elements;
}*/
