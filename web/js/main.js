document.addEventListener('DOMContentLoaded', () => {
    const tabButtons = document.querySelectorAll('.tab-btn');
    const container = document.querySelector('.container');
    const mylettersBtn = document.querySelector('.tab-btn.myletters');
    const myemployeesBtn = document.querySelector('.tab-btn.myemployees');

    mylettersBtn.addEventListener('click', () => {
        container.classList.remove('active');
    });
    myemployeesBtn.addEventListener('click', () => {
        container.classList.add('active');
    });


    tabButtons.forEach((btn) => {
        btn.addEventListener('click', () => {
            // Update tab state
            tabButtons.forEach(b => {
                b.classList.remove('active');
                b.setAttribute('aria-selected', 'false');

            });
            btn.classList.add('active');
            btn.setAttribute('aria-selected', 'true');
        });
    });
});

const qs = obj => new URLSearchParams(obj).toString();

document.getElementById('run1').addEventListener('click', async () => {
    const word = document.getElementById('p1word').value.trim();
    const url = '/api/prog1?' + qs({ word });
    document.getElementById('out1').textContent = 'Loading...';
    try {
        const res = await fetch(url);
        const txt = await res.text();
        document.getElementById('out1').textContent = txt;
    } catch (e) {
        document.getElementById('out1').textContent = 'Error: ' + e;
    }
});

// Prevent default form submissions so page does not reload and output remains visible
Array.from(document.querySelectorAll('form')).forEach(f => {
    f.addEventListener('submit', e => e.preventDefault());
});

document.getElementById('run2').addEventListener('click', async () => {
    const data = {
        name1: document.getElementById('a_name').value.trim(),
        age1: document.getElementById('a_age').value.trim(),
        years1: document.getElementById('a_yos').value.trim(),
        salary1: document.getElementById('a_salary').value.trim(),
        name2: document.getElementById('b_name').value.trim(),
        age2: document.getElementById('b_age').value.trim(),
        years2: document.getElementById('b_yos').value.trim(),
        salary2: document.getElementById('b_salary').value.trim(),
    };
    // Client-side validation
    const outEl = document.getElementById('out2');
    function bad(msg) { outEl.textContent = 'Validation: ' + msg; return false; }

    if (!data.name1) return bad('Employee A name is required');
    if (!data.name2) return bad('Employee B name is required');
    // basic name char check
    const nameRe = /^[A-Za-z'']+$/;
    if (!nameRe.test(data.name1)) return bad('Employee A name contains invalid characters');
    if (!nameRe.test(data.name2)) return bad('Employee B name contains invalid characters');

    if (!/^[0-9]+$/.test(data.age1)) return bad('Employee A age must be a positive integer');
    if (!/^[0-9]+$/.test(data.age2)) return bad('Employee B age must be a positive integer');
    if (Number(data.age1) <= 0) return bad('Employee A age must be > 0');
    if (Number(data.age2) <= 0) return bad('Employee B age must be > 0');

    if (!/^[0-9]+$/.test(data.years1)) return bad('Employee A years must be a non-negative integer');
    if (!/^[0-9]+$/.test(data.years2)) return bad('Employee B years must be a non-negative integer');

    if (!/^[0-9]+$/.test(data.salary1)) return bad('Employee A salary must be a non-negative integer');
    if (!/^[0-9]+$/.test(data.salary2)) return bad('Employee B salary must be a non-negative integer');

    // Passed validation; perform request
    const url = '/api/prog2?' + qs(data);
    outEl.textContent = 'Loading...';
    try {
        const res = await fetch(url);
        const txt = await res.text();
        outEl.textContent = txt;
    } catch (e) {
        outEl.textContent = 'Error: ' + e;
    }
});