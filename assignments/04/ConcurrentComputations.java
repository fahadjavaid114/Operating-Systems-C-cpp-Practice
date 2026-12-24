import java.util.Scanner;
public class ConcurrentComputations 
{
    static class EvenSumThread extends Thread 
    {
        private int N;
        private long result;
        public EvenSumThread(int N) 
        {
            this.N = N;
        }
        @Override
        public void run() 
        {
            long sum = 0;
            for (int i = 2; i <= N; i += 2) 
            {
                sum += i;
            }
            result = sum;
        }
        public long getResult() 
        {
            return result;
        }
    }
    static class OddSumThread extends Thread 
    {
        private int N;
        private long result;
        public OddSumThread(int N) 
        {
            this.N = N;
        }
        @Override
        public void run() 
        {
            long sum = 0;
            for (int i = 1; i <= N; i += 2) 
            {
                sum += i;
            }
            result = sum;
        }
        public long getResult() 
        {
            return result;
        }
    }
    static class FactorialThread extends Thread 
    {
        private int N;
        private long result;
        public FactorialThread(int N) 
        {
            this.N = N;
        }
        @Override
        public void run() 
        {
            long factorial = 1;
            for (int i = 1; i <= N; ++i) 
            {
                factorial *= i;
            }
            result = factorial;
        }
        public long getResult() 
        {
            return result;
        }
    }
    public static void main(String[] args) throws InterruptedException 
    {
        Scanner scanner = new Scanner(System.in);
        
        System.out.print("Enter a number: ");
        int N = scanner.nextInt();
        
        scanner.close();
        
        EvenSumThread evenThread = new EvenSumThread(N);
        OddSumThread oddThread = new OddSumThread(N);
        FactorialThread factorialThread = new FactorialThread(N);
        
        evenThread.start();
        oddThread.start();
        factorialThread.start();
        
        evenThread.join();
        oddThread.join();
        factorialThread.join();
        
        System.out.println("Computation Results:");
        System.out.println("Sum of Even Numbers: " + evenThread.getResult());
        System.out.println("Sum of Odd Numbers: " + oddThread.getResult());
        System.out.println("Factorial: " + factorialThread.getResult());
    }
}
