const ledStates = {};
document.querySelectorAll('.led .status').forEach((span, index) => {
    const key = `LED${index}`;
    const isOn = span.classList.contains('on');
    ledStates[key] = isOn;
});

document.querySelectorAll('.led .status').forEach((span, index) => {
    span.addEventListener('click', () => {
        const key = `LED${index}`;
        ledStates[key] = !ledStates[key];
        span.textContent = ledStates[key] ? 'ON' : 'OFF';
        span.classList.toggle('on', ledStates[key]);
        span.classList.toggle('off', !ledStates[key]);
        updateServer();
    });
});

document.getElementById('random').addEventListener('click', () => {
    const keys = Object.keys(ledStates);
    const randIndex = Math.floor(Math.random() * keys.length);
    const key = keys[randIndex];
    const span = document.querySelectorAll('.led .status')[randIndex];

    ledStates[key] = true;
    span.textContent = 'ON';
    span.classList.add('on');
    span.classList.remove('off');
    updateServer();
});

document.getElementById('all-on').addEventListener('click', () => {
    document.querySelectorAll('.led .status').forEach((span, index) => {
        const key = `LED${index}`;
        ledStates[key] = true;
        span.textContent = 'ON';
        span.classList.add('on');
        span.classList.remove('off');
    });
    updateServer();
});

document.getElementById('all-off').addEventListener('click', () => {
    document.querySelectorAll('.led .status').forEach((span, index) => {
        const key = `LED${index}`;
        ledStates[key] = false;
        span.textContent = 'OFF';
        span.classList.add('off');
        span.classList.remove('on');
    });
    updateServer();
});

function updateServer() {
    const query = Object.keys(ledStates)
        .map(key => `${key.toLowerCase()}=${ledStates[key] ? 1 : 0}`)
        .join('&');
    fetch(`/update?${query}`);
}

