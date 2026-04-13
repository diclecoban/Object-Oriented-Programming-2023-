package GTU.zip.OOP.Homework3;

public interface JavaContainer {

    void add(Object element);

    void remove(Object element);

    int size();

    Iterator getIterator();
}

/*public interface JavaContainer<T> {

    void add(T element);
    void remove(T element);
    int getSize();
    Iterator<T> getIterator();

    interface Iterator<T> {
        boolean hasNext(T element);
        T next();
    }
} */