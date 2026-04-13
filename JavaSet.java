package Homework3;

public class JavaSet implements JavaContainer {

    private Object[] elements;
    private int size;

    public JavaSet() {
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

/*public class JavaSet<T> implements JavaContainer<T> {
    private int size;
    private T[] array;
    private int initialCapacity=10;
    public JavaSet(int initialCapacity) {
        array = (T[]) new Object[initialCapacity];
        size = 0;
    }

    @Override
    public void add(T element) {
        for(int i=0; i<size; i++) {
            if (array[i].equals(element)) {
                System.out.println("This element already exists.");
                return;
            }
        }


        if (size == array.length) {
            resize(array.length * 2);
        }

        array[size++] = element;
    }

    @Override
    public void remove(T element) {
        int index = indexOf(element);
        if (index == -1) {
            System.out.println("This element does not exist.");
            return;
        }

        if (size > array.length / 4) {
            resize(array.length / 2);
        }

        System.arraycopy(array, index + 1, array, index, size - index - 1);
        size--;
    }

    @Override
    public int getSize() {
        return size;
    }

    @Override
    public boolean hasNext(T element) {
        for (int i = 0; i < size; i++) {
            if (array.equals(array[i])) {
                return true;
            }
        }
        return false;
    }

    public class Iterator<T> {
        boolean hasNext(T element) {
            for(int i=0; i<size; i++) {
                if (element.equals(array[i])){
                    if(i == size) {
                        return true;
                    }
                }
            }
            return false;
        }
        T next() {
            if(!hasNext(element)) {
                for(int i=0; i<size; i++) {
                    if (element.equals(array[i])){
                       return array[i+1];
                    }
                }
            }
        }
    }

    private void resize(int newLength) {
        T[] newArray = (T[]) new Object[newLength];
        System.arraycopy(array, 0, newArray, 0, size);
        array = newArray;
    }

} */