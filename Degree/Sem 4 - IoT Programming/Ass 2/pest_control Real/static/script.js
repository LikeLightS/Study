function load_metrics(){
    fetch("/api/metrics")
    .then(r => r.json())
    .then(data => {
        document.getElementById("light_level").textContent = data.light_level;
        document.getElementById("air").textContent = data.air;
        document.getElementById("ground").textContent = data.ground;
    });
}


function load_sensitivity(){
    fetch("/api/sensitivity")
    .then(r => r.json())
    .then(data => {
        document.getElementById("day_slider").value = data.day;
        document.getElementById("night_slider").value = data.night;
        document.getElementById("day_value").textContent = data.day;
        document.getElementById("night_value").textContent = data.night;
    });
}


function save_sensitivity(){
    const day = document.getElementById("day_slider").value;
    const night = document.getElementById("night_slider").value;
    fetch("/api/sensitivity", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({day: day, night: night})
    })
    .then(r => r.json())
    .then(() => {
        const status = document.getElementById("save_status");
        status.textContent = "Saved!";
        setTimeout(() => status.textContent = "", 2000);
    });
}


let line_chart = null;
let current_day = "today";
function load_line_graph(day = "today"){
    current_day = day
    document.querySelectorAll(".toggle-btn").forEach(btn => btn.classList.remove("active"));
    document.getElementById(`button_${day}`).classList.add("active");

    fetch(`/api/linegraph?day=${day}`)
    .then(r => r.json())
    .then(data => {
        const ctx = document.getElementById("line_chart").getContext("2d");

        if (line_chart) {
            line_chart.destroy();
        }

        line_chart = new Chart(ctx, {
            type: "line",
            data: {
                labels: data.label,
                datasets: [
                    {
                        label: "Air Triggers",
                        data: data.air,
                        borderColor: "#3498db",
                        backgroundColor: "rgba(52,152,219,0.2)",
                        tension: 0.3,
                        fill: true
                    },
                    {
                        label: "Ground Triggers",
                        data: data.ground,
                        borderColor: "#e74c3c",
                        backgroundColor: "rgba(231,76,60,0.2)",
                        tension: 0.3,
                        fill: true
                    },
                ]
            },
            options: {
                responsive: true,
                maintainAspectRatio: false,
                scales: {
                    y: {
                        beginAtZero: true,
                        ticks: { stepSize: 1 }
                    }
                }
            }
        });
    });
}


function load_logs(){
    fetch("/api/logs")
    .then(r => r.json())
    .then(rows => {
        const tbody = document.getElementById("log_table");
        tbody.innerHTML = "";
        rows.forEach(row => {
            tbody.innerHTML += `
                <tr>
                    <td>${row.id}</td>
                    <td>${row.light_level}</td>
                    <td>
                        <span class="tag ${row.air_motion ? 'yes' : 'no'}">
                            ${row.air_motion ? '1' : '0'}
                        </span>
                    </td>
                    <td>
                        <span class="tag ${row.ground_motion ? 'yes' : 'no'}">
                            ${row.ground_motion ? '1' : '0'}
                        </span>
                    </td>
                    <td>${row.timestamp}</td>
                </tr>
            `;
        });
    });
}


load_metrics();
load_sensitivity();
load_line_graph("today");
load_logs();
setInterval(load_metrics, 10000);
setInterval(load_logs, 10000);
setInterval(() => load_line_graph(current_day), 10000);