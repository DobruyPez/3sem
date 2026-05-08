using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace _11lab
{
    public class SampleClass
    {
        public int Number { get; set; }
        public string Name { get; set; }

        public SampleClass() {
            Number = 0; 
            Name = "Pol";
        }
        public SampleClass(int number, string name)
        {
            Number = number;
            Name = name;
        }

        public void Print(string message)
        {
            Console.WriteLine($"Message: {message}");
        }

        public int Add(int a, int b) => a + b;
    }

    public class AnotherClass
    {
        public void SayHello() => Console.WriteLine("Hello!");
        public int Multiply(int x, int y) => x * y;
    }
}
