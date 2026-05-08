// 1
const shape = {
    type: 'shape',
    color: null,
    size: null
};

const square = Object.create(shape);
square.type = 'square';
square.size = 'large';
square.color = 'yellow';

const smallSquare = Object.create(square);
smallSquare.size = 'small';

const circle = Object.create(shape);
circle.type = 'circle';
circle.size = 'large';

const greenCircle = Object.create(circle);
greenCircle.color = 'green';

const triangle = Object.create(shape);
triangle.type = 'triangle';
triangle.size = 'large';

const stripedTriangle = Object.create(triangle);
stripedTriangle.stripes = 3;

const greenCircleProperties = Object.keys(greenCircle).filter(
    prop => greenCircle[prop] !== null && greenCircle[prop] !== shape[prop]
);

const stripedTriangleProperties = Object.keys(stripedTriangle).filter(
    prop => stripedTriangle[prop] !== null && stripedTriangle[prop] !== triangle[prop]
);

const hasOwnColorProperty = smallSquare.hasOwnProperty('color');

console.log("Green Circle Properties:", greenCircleProperties);
console.log("Striped Triangle Properties:", stripedTriangleProperties);
console.log("Does Small Square have its own color property?", hasOwnColorProperty);

// 2
class Human {
    constructor(name, surname, birthYear, address) {
        this.name = name;
        this.surname = surname;
        this._birthYear = birthYear;
        this.address = address;
    }

    get age() {
        const currentYear = new Date().getFullYear();
        return currentYear - this._birthYear;
    }

    set age(value) {
        const currentYear = new Date().getFullYear();
        this._birthYear = currentYear - value;
    }

    updateAddress(newAddress) {
        this.address = newAddress;
    }
}

class Student extends Human {
    constructor(name, surname, birthYear, address, faculty, course, group, recordBookNumber) {
        super(name, surname, birthYear, address);
        this.faculty = faculty;
        this.course = course;
        this.group = group;
        this.recordBookNumber = recordBookNumber;
    }

    updateCourseAndGroup(newCourse, newGroup) {
        this.course = newCourse;
        this.group = newGroup;
    }

    getFullName() {
        return `${this.name} ${this.surname}`;
    }
}

class Faculty {
    constructor(name) {
        this.name = name;
        this.groupsCount = 0;
        this.studentsCount = 0;
        this.students = [];
    }

    addStudent(student) {
        this.students.push(student);
        this.studentsCount++;
    }

    updateGroupsCount(count) {
        this.groupsCount = count;
    }

    getDev() {
        return this.students.filter(student => student.recordBookNumber[2] === '3').length;
    }

    getGroup(group) {
        return this.students.filter(student => student.group === group);
    }
}

const student = new Student("John", "Doe", 2002, "123 Main St", "FIT", 2, "A1", "71201345");
const faculty = new Faculty("FIT");
faculty.addStudent(student);

console.log("Student Full Name:", student.getFullName());
console.log("DEV Students Count:", faculty.getDev());
console.log("Students in Group A1:", faculty.getGroup("A1"));
