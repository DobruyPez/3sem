document.addEventListener("DOMContentLoaded", function () {
    // Функции проверки
    function validateLastName() {
        const lastName = document.getElementById("last-name").value.trim();
        const errorElement = document.getElementById("last-name-error");
        if (!/^[а-яА-Яa-zA-Z]{1,20}$/.test(lastName)) {
            errorElement.textContent = "Поле не должно быть пустым и содержать только буквы русского или английского алфовитов (до 20 символов).";
            return false;
        }
        errorElement.textContent = "";
        return true;
    }

    function validateFirstName() {
        const firstName = document.getElementById("first-name").value.trim();
        const errorElement = document.getElementById("first-name-error");
        if (!/^[а-яА-Яa-zA-Z]{1,20}$/.test(firstName)) {
            errorElement.textContent = "Поле не должно быть пустым и содержать только буквы русского или английского алфовитов (до 20 символов).";
            return false;
        }
        errorElement.textContent = "";
        return true;
    }

    function validateEmail() {
        const email = document.getElementById("email").value.trim();
        const errorElement = document.getElementById("email-error");
        if (!/^[^\s@]+@[a-zA-Z]{2,5}\.[a-zA-Z]{2,3}$/.test(email)) {
            errorElement.textContent = "Недопустимый формат e-mail.";
            return false;
        }
        errorElement.textContent = "";
        return true;
    }

    function validatePhone() {
        const phone = document.getElementById("phone").value.trim();
        const errorElement = document.getElementById("phone-error");
        if (!/^\(0\d{2}\)\d{3}-\d{2}-\d{2}$/.test(phone)) {
            errorElement.textContent = "Поле должно быть заполнено в формате (0xx)xxx-xx-xx.";
            return false;
        }
        errorElement.textContent = "";
        return true;
    }

    function validateAbout() {
        const about = document.getElementById("about").value.trim();
        const errorElement = document.getElementById("about-error");
        if (about.length === 0 || about.length > 250) {
            errorElement.textContent = "Поле не должно быть пустым и содержать не более 250 символов.";
            return false;
        }
        errorElement.textContent = "";
        return true;
    }

    function validateForm() {
        const city = document.getElementById("city").value;
        const bgtu = document.getElementById("bgtu").checked;
        const course = document.querySelector('input[name="course"]:checked');

        if (city !== "minsk" || !bgtu || (course && course.value !== "3")) {
            const confirmResponse = confirm(
                "Вы выбрали:\n" +
                `Город: ${city}\n` +
                `Курс: ${course ? course.value : "не выбран"}\n` +
                `Учусь в БГТУ: ${bgtu ? "Да" : "Нет"}\n\n` +
                "Вы уверены, что хотите отправить форму с этими значениями?"
            );

            if (!confirmResponse) {
                alert("Пожалуйста, измените значения полей.");
                return false;
            }
        }
        return true;
    }

    // Добавление обработчиков событий
    document.getElementById("last-name").addEventListener("input", validateLastName);
    document.getElementById("first-name").addEventListener("input", validateFirstName);
    document.getElementById("email").addEventListener("input", validateEmail);
    document.getElementById("phone").addEventListener("input", validatePhone);
    document.getElementById("about").addEventListener("input", validateAbout);

    document.getElementById("validate-btn").addEventListener("click", function () {
        const isLastNameValid = validateLastName();
        const isFirstNameValid = validateFirstName();
        const isEmailValid = validateEmail();
        const isPhoneValid = validatePhone();
        const isAboutValid = validateAbout();

        if (isLastNameValid && isFirstNameValid && isEmailValid && isPhoneValid && isAboutValid) {
            if (validateForm()) {
                alert("Форма успешно прошла проверку и отправляется на сервер!");
            }
        }
    });
});
