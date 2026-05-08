using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace _9lab
{
    class UniversCollection<T>
    {
        private HashSet<T> hashSet;
        private Dictionary<int, T> dictionary;

        public UniversCollection()
        {
            hashSet = new HashSet<T>();
            dictionary = new Dictionary<int, T>();
        }

        public void FillHashSet(IEnumerable<T> items)
        {
            hashSet.UnionWith(items);
        }

        public void PrintHashSet()
        {
            Console.WriteLine("Коллекция (HashSet):");
            foreach (var item in hashSet)
            {
                Console.WriteLine(item + " ");
            }
        }

        public void RemoveFromHashSet(IEnumerable<T> itemsToRemove)
        {
            foreach (var item in itemsToRemove)
            {
                hashSet.Remove(item);
            }
        }

        public void AddToHashSet(IEnumerable<T> items)
        {
            hashSet.UnionWith(items);
        }

        public void FillDictionaryFromHashSet()
        {
            dictionary.Clear();
            int key = 1;
            foreach (var item in hashSet)
            {
                dictionary[key++] = item;
            }
        }

        public void PrintDictionary()
        {
            Console.WriteLine("Коллекция (Dictionary):");
            foreach (var pair in dictionary)
            {
                Console.WriteLine($"Ключ: {pair.Key}, Значение: {pair.Value}");
            }
        }

        public bool FindInDictionary(T value)
        {
            return dictionary.ContainsValue(value);
        }
    }
}
