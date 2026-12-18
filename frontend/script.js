 
const checkButton = document.getElementById("checkStrength");

if (checkButton)
{
    checkButton.addEventListener("click", async function()
    {
        const password = document.getElementById("strengthPassword").value;
        const resultArea = document.getElementById("strengthResult");

        if (password === "")
        {
            resultArea.textContent = "Please enter a password!";
            return;
        }

        resultArea.textContent = "Checking password...";

        try
        {
            const response = await fetch("/api/strength", {
                method: "POST",
                headers: {
                    "Content-Type": "application/json"
                },
                body: JSON.stringify({
                    password: password
                })
            });

            if (!response.ok)
            {
                throw new Error("Server error");
            }

            const data = await response.json();
            resultArea.textContent = data.result;
        }
        catch (error)
        {
            resultArea.textContent = "Could not connect to the C++ server!";
        }
    });
}

// Password Score and Tips
const scoreButton = document.getElementById("checkScore");

if (scoreButton)
{
    scoreButton.addEventListener("click", async function()
    {
        const password = document.getElementById("scorePassword").value;
        const resultArea = document.getElementById("scoreResult");

        if (password === "")
        {
            resultArea.textContent = "Please enter a password!";
            return;
        }

        resultArea.textContent = "Calculating score...";

        try
        {
            const response = await fetch("/api/score", {
                method: "POST",
                headers: {
                    "Content-Type": "application/json"
                },
                body: JSON.stringify({
                    password: password
                })
            });

            if (!response.ok)
            {
                throw new Error("Server error");
            }

            const data = await response.json();
            resultArea.textContent = data.result;
        }
        catch (error)
        {
            resultArea.textContent = "Could not connect to the C++ server!";
        }
    });
}

// Password Generator
const generateButton = document.getElementById("generatePassword");

if (generateButton)
{
    generateButton.addEventListener("click", async function()
    {
        const length = Number(document.getElementById("passwordLength").value);
        const resultArea = document.getElementById("generatedPassword");

        if (length < 8 || length > 30)
        {
            resultArea.textContent = "Please enter a length between 8 and 30!";
            return;
        }

        resultArea.textContent = "Generating password...";

        try
        {
            const response = await fetch("/api/generate", {
                method: "POST",
                headers: {
                    "Content-Type": "application/json"
                },
                body: JSON.stringify({
                    length: length
                })
            });

            if (!response.ok)
            {
                throw new Error("Server error");
            }

            const data = await response.json();
            resultArea.textContent = "Generated Password: " + data.result;
        }
        catch (error)
        {
            resultArea.textContent = "Could not connect to the C++ server!";
        }
    });
}

// Crack Time Estimate
const crackTimeButton = document.getElementById("checkCrackTime");

if (crackTimeButton)
{
    crackTimeButton.addEventListener("click", async function()
    {
        const password = document.getElementById("crackPassword").value;
        const resultArea = document.getElementById("crackTimeResult");

        if (password === "")
        {
            resultArea.textContent = "Please enter a password!";
            return;
        }

        resultArea.textContent = "Estimating crack time...";

        try
        {
            const response = await fetch("/api/cracktime", {
                method: "POST",
                headers: {
                    "Content-Type": "application/json"
                },
                body: JSON.stringify({
                    password: password
                })
            });

            if (!response.ok)
            {
                throw new Error("Server error");
            }

            const data = await response.json();
            resultArea.textContent = data.result;
        }
        catch (error)
        {
            resultArea.textContent = "Could not connect to the C++ server!";
        }
    });
}

// Cipher Lab
const cipherButton = document.getElementById("runCipher");

if (cipherButton)
{
    cipherButton.addEventListener("click", async function()
    {
        const message = document.getElementById("cipherMessage").value;
        const shift = Number(document.getElementById("cipherShift").value);
        const choice = Number(document.getElementById("cipherChoice").value);
        const resultArea = document.getElementById("cipherResult");

        if (message.trim() === "")
        {
            resultArea.textContent = "Please enter a message!";
            return;
        }

        if (!Number.isInteger(shift) || shift < 0)
        {
            resultArea.textContent = "Shift cannot be negative!";
            return;
        }

        resultArea.textContent = "Processing message...";

        try
        {
            const response = await fetch("/api/cipher", {
                method: "POST",
                headers: {
                    "Content-Type": "application/json"
                },
                body: JSON.stringify({
                    message: message,
                    shift: shift,
                    choice: choice
                })
            });

            if (!response.ok)
            {
                throw new Error("Server error");
            }

            const data = await response.json();
            resultArea.textContent = "Result: " + data.result;
        }
        catch (error)
        {
            resultArea.textContent = "Could not connect to the C++ server!";
        }
    });
}

// Brute Force Demo
const bruteButton = document.getElementById("runBruteForce");

if (bruteButton)
{
    bruteButton.addEventListener("click", async function()
    {
        const password = document.getElementById("brutePassword").value;
        const resultArea = document.getElementById("bruteResult");

        if (!/^[0-9]$/.test(password))
        {
            resultArea.textContent = "Please enter exactly one digit (0-9)!";
            return;
        }

        resultArea.textContent = "Running Brute Force Demo...";

        try
        {
            const response = await fetch("/api/bruteforce", {
                method: "POST",
                headers: {
                    "Content-Type": "application/json"
                },
                body: JSON.stringify({
                    password: password
                })
            });

            if (!response.ok)
            {
                throw new Error("Server error");
            }

            const data = await response.json();
            resultArea.textContent = data.result;
        }
        catch (error)
        {
            resultArea.textContent = "Could not connect to the C++ server!";
        }
    });
}
