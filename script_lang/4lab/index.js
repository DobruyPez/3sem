//1
let products = new Set();

function addProduct1(product) {
    if (product && typeof product === 'string') {
        products.add(product.trim());
        console.log(`Товар "${product}" добавлен.`);
    } 
    else {
        console.log("Некорректный ввод. Пожалуйста, введите название товара.");
    }
}

function removeProduct(product) {
    if (hasProduct(product)) {
        products.delete(product);
        console.log(`Товар "${product}" удален.`);
    } 
    else {
        console.log(`Товара "${product}" нет в списке.`);
    }
}

function hasProduct(product) {
    return products.has(product);
}

function getProductCount1() {
    return products.size;
}

function manageProducts() {
    let action;
    
    while (true) {
        action = prompt(`Выберите действие:
        1: Добавить товар
        2: Удалить товар
        3: Проверить наличие товара
        4: Показать количество товаров
        5: Показать список товаров
        Введите 'exit' для выхода`).toLowerCase();

        if (action === 'exit') {
            console.log("Выход из программы.");
            break;
        }

        switch (action) {
            case '1':
                let productToAdd = prompt("Введите название товара для добавления:");
                addProduct1(productToAdd);
                break;

            case '2':
                let productToRemove = prompt("Введите название товара для удаления:");
                removeProduct(productToRemove);
                break;

            case '3':
                let productToCheck = prompt("Введите название товара для проверки:");
                if (hasProduct(productToCheck)) {
                    console.log(`Товар "${productToCheck}" есть в списке.`);
                } else {
                    console.log(`Товара "${productToCheck}" нет в списке.`);
                }
                break;

            case '4':
                console.log(`Количество товаров: ${getProductCount1()}`);
                break;

            case '5':
                console.log("Список товаров:", Array.from(products));
                break;

            default:
                console.log("Некорректный ввод. Пожалуйста, выберите действие от 1 до 5.");
                break;
        }
    }
}

manageProducts();

//2
let students = new Set();

function addStudent(id, group, name) {
    if (!id || !group || !name) {
        console.log("Некорректный ввод. Все поля (id, группа, ФИО) должны быть заполнены.");
        return;
    }

    if ([...students].some(student => student.id === id)) {
        console.log(`Студент с номером зачетки ${id} уже существует.`);
    } 
    else {
        students.add({ id, group, name });
        console.log(`Студент ${name} добавлен.`);
    }
}

function removeStudentById(id) {
    let studentFound = false;
    students.forEach(student => {
        if (student.id === id) {
            students.delete(student);
            studentFound = true;
            console.log(`Студент с номером зачетки ${id} удален.`);
        }
    });

    if (!studentFound) {
        console.log(`Студент с номером зачетки ${id} не найден.`);
    }
}

function filterStudentsByGroup(group) {
    const filtered = [...students].filter(student => student.group === group);
    if (filtered.length === 0) {
        console.log(`Студенты из группы ${group} не найдены.`);
    } 
    else {
        console.log(`Студенты из группы ${group}:`, filtered);
    }
    return filtered;
}

function sortStudentsById() {
    const sorted = [...students].sort((a, b) => a.id - b.id);
    console.log("Студенты, отсортированные по номеру зачетки:", sorted);
    return sorted;
}

function manageStudents() {
    let action;

    while (true) {
        action = prompt(`Выберите действие:
        1: Добавить студента
        2: Удалить студента по номеру зачетки
        3: Фильтровать студентов по группе
        4: Сортировать студентов по номеру зачетки
        5: Показать список всех студентов
        Введите 'exit' для выхода`).toLowerCase();

        if (action === 'exit') {
            console.log("Выход из программы.");
            break;
        }

        switch (action) {
            case '1':
                let id = prompt("Введите номер зачетки студента:");
                let group = prompt("Введите группу студента:");
                let name = prompt("Введите ФИО студента:");
                addStudent(id, group, name);
                break;

            case '2':
                let idToRemove = prompt("Введите номер зачетки студента для удаления:");
                removeStudentById(idToRemove);
                break;

            case '3':
                let groupToFilter = prompt("Введите группу для фильтрации студентов:");
                filterStudentsByGroup(groupToFilter);
                break;

            case '4':
                sortStudentsById();
                break;

            case '5':
                console.log("Список всех студентов:", Array.from(students));
                break;

            default:
                console.log("Некорректный ввод. Пожалуйста, выберите действие от 1 до 5.");
                break;
        }
    }
}

manageStudents()

//3
let cart = new Map();

function addProduct(id, name, quantity, price) {
    if (cart.has(id)) {
        console.log(`Товар с id ${id} уже существует.`);
    } else {
        cart.set(id, { name, quantity, price });
        console.log(`Товар "${name}" добавлен.`);
    }
}

function removeProductById(id) {
    if (cart.has(id)) {
        cart.delete(id);
        console.log(`Товар с id ${id} удален.`);
    } 
    else {
        console.log(`Товар с id ${id} не найден.`);
    }
}

function removeProductsByName(name) {
    let found = false;
    cart.forEach((value, key) => {
        if (value.name === name) {
            cart.delete(key);
            found = true;
        }
    });
    if (found) {
        console.log(`Товары с названием "${name}" удалены.`);
    } 
    else {
        console.log(`Товары с названием "${name}" не найдены.`);
    }
}

function updateProductQuantity(id, newQuantity) {
    if (cart.has(id)) {
        let product = cart.get(id);
        product.quantity = newQuantity;
        cart.set(id, product);  // Обновляем объект товара в Map
        console.log(`Количество товара с id ${id} обновлено на ${newQuantity}.`);
    } 
    else {
        console.log(`Товар с id ${id} не найден.`);
    }
}

function updateProductPrice(id, newPrice) {
    if (cart.has(id)) {
        let product = cart.get(id);
        product.price = newPrice;
        cart.set(id, product);  // Обновляем объект товара в Map
        console.log(`Стоимость товара с id ${id} обновлена на ${newPrice}.`);
    } 
    else {
        console.log(`Товар с id ${id} не найден.`);
    }
}

function getProductCount() {
    return cart.size;
}

function getTotalCost() {
    let total = 0;
    cart.forEach(product => {
        total += product.quantity * product.price;
    });
    return total;
}

// Пример использования
addProduct(1, "Apple", 5, 10);
addProduct(2, "Banana", 3, 7);
addProduct(3, "Orange", 10, 8);
addProduct(4, "Apple", 2, 10);  // Товар с повторяющимся названием, но с другим id

console.log(`Общее количество позиций: ${getProductCount()}`);
console.log(`Общая стоимость: ${getTotalCost()}`);

updateProductQuantity(1, 7); 
updateProductPrice(2, 6);    
removeProductById(3);        
removeProductsByName("Apple"); 

console.log(`Общее количество позиций после изменений: ${getProductCount()}`);
console.log(`Общая стоимость после изменений: ${getTotalCost()}`);


//4
let cache = new WeakMap();

function expensiveCalculation(params) {
    if (cache.has(params)) {
        return cache.get(params);
    } 
    else {
        let result = performExpensiveOperation(params);  
        cache.set(params, result);
        return result;
    }
}

function performExpensiveOperation(params) {
    return params.reduce((a, b) => a + b, 0);  
}

let params1 = [1, 2, 3];
let params2 = [4, 5, 6];

console.log(expensiveCalculation(params1)); 
console.log(expensiveCalculation(params1)); 

console.log(expensiveCalculation(params2)); 
console.log(expensiveCalculation(params2)); 
