// Задание 1 
function basicOperation(operation, value1, value2) {
    switch (operation) {
        case '+':
            return value1 + value2;
        case '-':
            return value1 - value2;
        case '*':
            return value1 * value2;
        case '/':
            return value2 !== 0 ? value1 / value2 : 'Ошибка: деление на ноль';
        default:
            return 'Неправильноя операция';
    }
}
let operation = prompt('Введите операцию',);
let num1 = +prompt('Введите первую цифру',);
let num2 = Number(prompt('Введите вторую цифру',));
let result1 = basicOperation(operation, num1, num2); // result = 15
console.log(result1);

// Задание 2
// function sumOfCubes(n) {
//     let sum = 0;
//     for (let i = 1; i <= n; i++) {
//         sum += Math.pow(i, 3);
//     }
//     return sum;
// }
// let num4 = Number(prompt('Введите цифру',));
// let result2 = sumOfCubes(num4); 
// console.log(result2);

// Задание 3
function average(arr) {
    if (arr.length === 0) return 0;
    let sum = arr.reduce((acc, num) => acc + num, 0);
    return sum / arr.length;
}
let flag = true
let length = Number(prompt('Введите размер массива'));
let arr = [0]; 
let i = 0;
while (i < length) {  
    let num = prompt('Введите цифру для заполнения массива (введите "break" для завершения цикла)');

    if (num === 'break') {
        break;  // Прерываем цикл, если введено 'break'
    } else {
        arr[i] = Number(num);  // Преобразуем введенное значение в число и добавляем в массив
        i++;
    }
}
console.log(arr);
let result3 = average(arr);
console.log(result3);

// Задание 4
function reverseAlphabetOnly(str) {
    let filteredStr = str.split('').filter(char => /[a-zA-Z]/.test(char)).reverse().join('');
    return filteredStr;
}
let result4 = reverseAlphabetOnly("JavaScript"); // "tpircSavaJ"
let result5 = reverseAlphabetOnly("JavaScr53э? ipt"); // "tpircSavaJ"
console.log(result4);
console.log(result5);
// Задание 5
function repeatString(n, s) {
    return s.repeat(n);
}
let result6 = repeatString(3, "abc"); // "abcabcabc"
console.log(result6);
// Задание 6
function arrayDifference(arr1, arr2) {
    return arr1.filter(str => !arr2.includes(str));
}
let result7 = arrayDifference(["apple", "banana", "cherry"], ["banana", "cherry"]); // ["apple"]
console.log(result7);

