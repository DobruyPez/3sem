//1
console.log('//1'); 
const flattenArrays = (arr1, arr2) => [...arr1, ...arr2].reduce((acc, val) => acc.concat(Array.isArray(val) ? flattenArrays([], val) : val), []);

const array1 = [1, [1, 2, [3, 4]]]
const array2 = [2, 4];
console.log(flattenArrays(array1, array2).join(' ')); 

//2
console.log('//2'); 
const deepSum = (arr) => arr.reduce((acc, val) => acc + (Array.isArray(val) ? deepSum(val) : val), 0);

const nestedArray = [1, [2, 3], [4, [5, 6]]];
console.log(deepSum(nestedArray)); 

//3
console.log('//3'); 
const groupByGroupId = (students) => students
    .filter(student => student.age > 17)
    .reduce((acc, student) => {
        if (!acc[student.groupId]) {
            acc[student.groupId] = [];
        }
        acc[student.groupId].push(student);
        return acc;
    }, {});

const students = [
    {name: 'John', age: 18, groupId: 1},
    {name: 'Jane', age: 17, groupId: 1},
    {name: 'Jack', age: 19, groupId: 2},
    {name: 'Jill', age: 20, groupId: 1},
];

console.log(groupByGroupId(students));


//4
console.log('//4'); 
const asciiDifference = (str) => {
    let total1 = str.split('').map(char => char.charCodeAt(0)).join('');
    let total2 = total1.replace(/7/g, '1');

    console.log('total1:', total1); 
    console.log('total2:', total2); 

};

asciiDifference('ABC');


//5
console.log('//5'); 
const extend = (...objects) => {
    const result = Object.assign({}, ...objects);

    objects.forEach(obj => {
        Object.keys(obj).forEach(key => {
            if (result.hasOwnProperty(key)) {
                delete result[key];
            }
        });
    });

    objects.forEach(obj => {
        Object.keys(obj).forEach(key => {
            if (!result.hasOwnProperty(key)) {
                result[key] = obj[key];
            }
        });
    });

    return result;
};


console.log(extend({a: 1, b: 2}, {c: 3}));

console.log(extend({a: 1, b: 2}, {c: 3}, {d: 4}));

console.log(extend({a: 1, b: 2}, {a: 3, c: 3}));

//6
console.log('//6'); 
const buildTower = (nFloors) => {
    const tower = [];
    for (let i = 0; i < nFloors; i++) {
        const spaces = ' '.repeat(nFloors - i - 1);
        const stars = '*'.repeat(2 * i + 1);
        tower.push(`${spaces}${stars}${spaces}`);
    }
    return tower.join('\n');
};

console.log(buildTower(90));


