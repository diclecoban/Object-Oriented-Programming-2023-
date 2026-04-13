package Homework3;

public class Main {

    public static void main(String[] args) {
        // Test JavaSet
        JavaSet set1 = new JavaSet();
        set1.add("Element1");
        set1.add("Element2");

        JavaSet set2 = new JavaSet();
        set2.add("Element3");
        set2.add("Element4");

        System.out.println("Set1 Size: " + set1.size());
        System.out.println("Set2 Size: " + set2.size());

        // Test JavaVector
        JavaVector vector1 = new JavaVector();
        vector1.add("ElementA");
        vector1.add("ElementB");

        JavaVector vector2 = new JavaVector();
        vector2.add("ElementC");
        vector2.add("ElementD");

        System.out.println("Vector1 Size: " + vector1.size());
        System.out.println("Vector2 Size: " + vector2.size());

        // Save sets to text files
        saveToFile("set1.txt", set1.toString());
        saveToFile("set2.txt", set2.toString());

        // Save vectors to text files
        saveToFile("vector1.txt", vector1.toString());
        saveToFile("vector2.txt", vector2.toString());
    }

    private static void saveToFile(String fileName, String content) {
        try (FileWriter fileWriter = new FileWriter(fileName)) {
            fileWriter.write(content);
            System.out.println("Saved to file: " + fileName);
        } catch (IOException e) {
            System.err.println("Error saving to file: " + fileName);
            e.printStackTrace();
        }
    }
}