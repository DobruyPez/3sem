
//1
console.log("//1")
function makeCounter() {
    let currentCount = 1
    
    return function() {
        return currentCount++;
    };
}

let counter = makeCounter();

console.log(counter());           //1
console.log(counter());           //2
console.log(counter());           //3

let counter2 = makeCounter();
console.log(counter2());          //1

let currentCouunt = 1;

function makeCouunter() {
    return function() {
        return currentCouunt++;
    };
}

let couunter = makeCouunter();
let couunter1 = makeCouunter();

console.log(couunter());          //1
console.log(couunter());          //2

console.log(couunter1());         //3
console.log(couunter1());         //4

//2
console.log("//2")
function volumeWithFixedLength(length) {
    return function(width, height) {
        return length * width * height;
    };
}

const volumeWithLength5 = volumeWithFixedLength(5);

console.log(volumeWithLength5(3, 10));  
console.log(volumeWithLength5(4, 8));   
console.log(volumeWithLength5(2, 6));   

//3
console.log("//3");
function* moveObject() {
    let x = 0, y = 0;
    
    while (true) {
        const direction = prompt("Введите команду (left, right, up, down) или 'break' для завершения:");
        
        if (direction === 'break') {
            return;  
        }
        
        switch (direction) {
            case 'left':
                x -= 10;
                break;
            case 'right':
                x += 10;
                break;
            case 'up':
                y += 10;
                break;
            case 'down':
                y -= 10;
                break;
            default:
                console.log("Неверная команда!");
                continue;  
        }
        
        yield { x, y };  
    }
}

const generator = moveObject();
let result;

while (true) {
    const nextMove = generator.next();  
    if (nextMove.done) break;  
    result = nextMove.value;
    console.log(`Координаты объекта: x = ${result.x}, y = ${result.y}`);
}

//4
console.log("//4");
var a = 10;
let b = 20;
const c = 30;

function myFunction() {
    console.log("Hello from myFunction!");
}

console.log(window.a);  
console.log(window.b);  
console.log(window.c);  
console.log(window.myFunction);

window.a = 100;
console.log(a);

window.myFunction = function() {
    console.log("This is a new function!");
}

myFunction();  

