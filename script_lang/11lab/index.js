// Класс Task
class Task {
    static nextId = 1;

    constructor(title, isCompleted = false) {
        this.id = Task.nextId++;
        this.title = title;
        this.isCompleted = isCompleted;
    }

    // Метод для изменения названия задачи
    updateTitle(newTitle) {
        this.title = newTitle;
    }

    // Метод для изменения состояния задачи
    toggleState() {
        this.isCompleted = !this.isCompleted;
    }

    // Метод для получения информации о задаче
    getInfo() {
        return {
            id: this.id,
            title: this.title,
            isCompleted: this.isCompleted
        };
    }
}

// Класс Todolist
class Todolist {
    static nextId = 1;

    constructor(name) {
        this.id = Todolist.nextId++;
        this.name = name;
        this.tasks = [];
    }

    // Метод для изменения названия списка дел
    updateName(newName) {
        this.name = newName;
    }

    // Метод для добавления новой задачи
    addTask(title) {
        const task = new Task(title);
        this.tasks.push(task);
    }

    // Метод для фильтрации задач по состоянию
    filterTasksByState(isCompleted) {
        return this.tasks.filter(task => task.isCompleted === isCompleted);
    }

    // Метод для получения всех задач
    getAllTasks() {
        return this.tasks.map(task => task.getInfo());
    }
}

// Демонстрация работы
const todo1 = new Todolist("Покупки");
todo1.addTask("Купить молоко");
todo1.addTask("Купить хлеб");
todo1.addTask("Купить яйца");

const todo2 = new Todolist("Рабочие задачи");
todo2.addTask("Сделать отчет");
todo2.addTask("Проверить почту");
todo2.addTask("Позвонить клиенту");

// Изменяем состояние задачи
todo1.tasks[0].toggleState();
todo2.tasks[1].toggleState();

// Фильтруем задачи
console.log("Выполненные задачи в списке 'Покупки':", todo1.filterTasksByState(true));
console.log("Невыполненные задачи в списке 'Рабочие задачи':", todo2.filterTasksByState(false));

// Выводим все задачи
console.log("Все задачи в списке 'Покупки':", todo1.getAllTasks());
console.log("Все задачи в списке 'Рабочие задачи':", todo2.getAllTasks());
