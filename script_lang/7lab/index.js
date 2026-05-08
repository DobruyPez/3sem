// 1. Объект person с методами greet и ageAfterYears
console.log("//1");
const person = {
    name: "John",
    age: 30,
    greet() {
        return `Hello, ${this.name}!`;
    },
    ageAfterYears(years) {
        return this.age + years;
    }
};

console.log(person.greet());
console.log(person.ageAfterYears(5));

// 2. Объект car с методом getInfo
console.log("//2");
const car = {
    model: "Toyota Camry",
    year: 2020,
    getInfo() {
        return `Model: ${this.model}, Year: ${this.year}`;
    }
};

console.log(car.getInfo());

// 3. Функция-конструктор Book
console.log("//3");
function Book(title, author) {
    this.title = title;
    this.author = author;
    this.getTitle = function() {
        return this.title;
    };
    this.getAuthor = function() {
        return this.author;
    };
}

const book = new Book("1984", "George Orwell");
console.log(book.getTitle());
console.log(book.getAuthor());

// 4. Объект team с массивом игроков и методом для вывода информации
console.log("//4");
const team = {
    players: ["Alice", "Bob", "Charlie"],
    showPlayers() {
        this.players.forEach(player => {
            console.log(`Player: ${player}`);
        });
    }
};

team.showPlayers();

// 5. Модуль counter с инкапсуляцией переменной count
console.log("//5");
const counter = (function() {
    let count = 0;
    return {
        increment() {
            return ++count;
        },
        decrement() {
            return --count;
        },
        getCount() {
            return count;
        }
    };
})();

console.log(counter.increment()); // 1
console.log(counter.increment()); // 2
console.log(counter.decrement()); // 1
console.log(counter.getCount()); // 1

// 6. Объект item с неизменяемым свойством price
console.log("//6");
let item = {};
Object.defineProperty(item, 'price', {
    value: 100,
    writable: true,
    configurable: true
});
item.price = 200; // Изменение разрешено
console.log(item.price); // 200
delete item.price; // Удаление разрешено

Object.defineProperty(item, 'price', {
    writable: false,
    configurable: false
});
item.price = 300; // Не изменится
console.log(item.price); // undefined

// 7. Объект circle с геттером для площади и сеттером для радиуса
console.log("//7");
const circle = {
    _radius: 5,
    get area() {
        return Math.PI * this._radius ** 2;
    },
    get radius() {
        return this._radius;
    },
    set radius(value) {
        if (value > 0) this._radius = value;
    }
};

console.log(circle.area);
circle.radius = 10;
console.log(circle.area);

// 8. Объект car с неизменяемыми свойствами make, model, и year
console.log("//8");
let car2 = {};
Object.defineProperties(car2, {
    make: { value: "Ford", writable: true, configurable: true },
    model: { value: "Mustang", writable: true, configurable: true },
    year: { value: 2021, writable: true, configurable: true }
});

Object.defineProperties(car2, {
    make: { writable: false, configurable: false },
    model: { writable: false, configurable: false },
    year: { writable: false, configurable: false }
});

// 9. Массив с геттером sum для вычисления суммы элементов
console.log("//9");
const numbers = [1, 2, 3];
Object.defineProperty(numbers, 'sum', {
    get() {
        return this.reduce((total, num) => total + num, 0);
    }
});

console.log(numbers.sum); // 6

// 10. Объект rectangle с геттерами и сеттерами для ширины и высоты
console.log("//10");
const rectangle = {
    _width: 10,
    _height: 5,
    get area() {
        return this._width * this._height;
    },
    get width() {
        return this._width;
    },
    set width(value) {
        if (value > 0) this._width = value;
    },
    get height() {
        return this._height;
    },
    set height(value) {
        if (value > 0) this._height = value;
    }
};

console.log(rectangle.area); // 50
rectangle.width = 20;
rectangle.height = 10;
console.log(rectangle.area); // 200

// 11. Объект user с геттером и сеттером для полного имени
console.log("//11");
const user = {
    firstName: "John",
    lastName: "Doe",
    get fullName() {
        return `${this.firstName} ${this.lastName}`;
    },
    set fullName(name) {
        [this.firstName, this.lastName] = name.split(" ");
    }
};

console.log(user.fullName); // "John Doe"
user.fullName = "Jane Smith";
console.log(user.fullName); // "Jane Smith"
console.log(user.firstName); // "Jane"
console.log(user.lastName); // "Smith"
