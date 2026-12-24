import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.concurrent.Callable;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.Future;

public class searchSubstr 
{
    private static class SubstringTask implements Callable<List<Integer>> 
    {
        private final String text;
        private final String substring;

        public SubstringTask(String text, String substring) 
        {
            this.text = text;
            this.substring = substring;
        }

        @Override
        public List<Integer> call() 
        {
            List<Integer> indices = new ArrayList<>();
            int index = text.indexOf(substring);
            
            while (index != -1) 
            {
                indices.add(index);
                index = text.indexOf(substring, index + 1);
            }
            
            return indices;
        }
    }

    public static Map<Character, Integer> getCharacterFrequency(String[] strings) 
    {
        Map<Character, Integer> frequencyMap = new HashMap<>();
        
        for (String str : strings) 
        {
            for (char c : str.toCharArray()) 
            {
                frequencyMap.put(c, frequencyMap.getOrDefault(c, 0) + 1);
            }
        }
        
        return frequencyMap;
    }

    public static Map<String, List<Integer>> searchSubstring(String[] strings, String substring) 
    {
        ExecutorService executor = Executors.newFixedThreadPool(strings.length);
        
        Map<String, List<Integer>> results = new HashMap<>();
        
        try 
        {
            List<Future<List<Integer>>> futures = new ArrayList<>();
            
            for (String str : strings) 
            {
                SubstringTask task = new SubstringTask(str, substring);
                futures.add(executor.submit(task));
            }
            
            for (int i = 0; i < strings.length; i++) 
            {
                results.put(strings[i], futures.get(i).get());
            }
        } 
        catch (Exception e) 
        {
            e.printStackTrace();
        } 
        finally 
        {
            executor.shutdown();
        }
        
        return results;
    }

    public static void main(String[] args) 
    {
        String[] testStrings = 
        {
            "Hello WOrld.", "My Name is Khan, Hello.","abcdefgh"
        };
        String searchSubstring = "Hello";

        Map<String, List<Integer>> substringResults = searchSubstring(testStrings, searchSubstring);
        
        System.out.println("Substring Search Results:");
        substringResults.forEach((str, indices) -> 
        {
            System.out.println("String: \"" + str + "\"");
            System.out.println("Substring \"" + searchSubstring + "\" found at indices: " + indices);
        });

        Map<Character, Integer> charFrequencies = getCharacterFrequency(testStrings);
        
        System.out.println("\nCharacter Frequencies:");
        charFrequencies.entrySet().stream()
            .sorted(Map.Entry.<Character, Integer>comparingByValue().reversed())
            .forEach(entry -> 
                System.out.println("'" + entry.getKey() + "': " + entry.getValue())
            );
    }
}
