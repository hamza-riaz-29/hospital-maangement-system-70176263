// script.js  -  Talks to the C++ server and draws the results on the page.

let currentView = "patients";   // "patients" (linked list) or "sorted" (BST)

// ---------- helpers ----------

// Ask the server for JSON
async function getData(url) {
  const response = await fetch(url);
  return response.json();
}

// Send form data to the server
async function postData(url, data) {
  const response = await fetch(url, {
    method: "POST",
    body: new URLSearchParams(data)
  });
  const json = await response.json();
  if (!response.ok) throw new Error(json.error);
  return json;
}

// Stop user text from being treated as HTML
function safe(text) {
  const div = document.createElement("div");
  div.textContent = text;
  return div.innerHTML;
}

function showMessage(text) {
  const toast = document.getElementById("toast");
  toast.textContent = text;
  toast.style.display = "block";
  setTimeout(() => toast.style.display = "none", 2500);
}

// ---------- drawing ----------

async function loadStats() {
  const s = await getData("/api/stats");
  document.getElementById("total").textContent = s.total;
  document.getElementById("waiting").textContent = s.waiting;
  document.getElementById("treated").textContent = s.treated;
  document.getElementById("treeHeight").textContent = s.treeHeight;
}

async function loadQueue() {
  const list = await getData("/api/queue");
  const box = document.getElementById("queue");
  if (list.length === 0) {
    box.innerHTML = '<p class="empty">No one is waiting</p>';
    return;
  }
  box.innerHTML = list.map((p, i) => `
    <div class="item">
      ${i === 0 ? '<div class="label">FRONT</div>' : ""}
      <b>${safe(p.name)}</b>#${p.id}
    </div>`).join("");
}

async function loadHistory() {
  const list = await getData("/api/history");
  const box = document.getElementById("history");
  if (list.length === 0) {
    box.innerHTML = '<p class="empty">No one has been treated yet</p>';
    return;
  }
  box.innerHTML = list.map((p, i) => `
    <div class="item">
      ${i === 0 ? '<span class="label">TOP · </span>' : ""}
      <b>${safe(p.name)}</b> (#${p.id}): ${safe(p.disease)}
    </div>`).join("");
}

async function loadTable() {
  const list = await getData("/api/" + currentView);
  const table = document.getElementById("table");
  if (list.length === 0) {
    table.innerHTML = '<tr><td colspan="5" class="empty">No patients yet</td></tr>';
    return;
  }
  table.innerHTML = list.map(p => `
    <tr>
      <td>${p.id}</td>
      <td>${safe(p.name)}</td>
      <td>${p.age}</td>
      <td>${safe(p.disease)}</td>
      <td><span class="badge ${p.status}">${p.status}</span></td>
    </tr>`).join("");
}

function refreshAll() {
  loadStats();
  loadQueue();
  loadHistory();
  loadTable();
}

// ---------- events ----------

// Register patient
document.getElementById("addForm").addEventListener("submit", async (e) => {
  e.preventDefault();
  try {
    const p = await postData("/api/add", {
      name: document.getElementById("name").value.trim(),
      age: document.getElementById("age").value,
      disease: document.getElementById("disease").value.trim()
    });
    showMessage(`${p.name} added with ID #${p.id}`);
    e.target.reset();
    refreshAll();
  } catch (err) {
    showMessage(err.message);
  }
});

// Treat next patient (dequeue + push)
document.getElementById("treatBtn").addEventListener("click", async () => {
  try {
    const p = await postData("/api/treat", {});
    showMessage(`${p.name} has been treated`);
    refreshAll();
  } catch (err) {
    showMessage(err.message);
  }
});

// Search
document.getElementById("searchForm").addEventListener("submit", async (e) => {
  e.preventDefault();
  const type = document.getElementById("searchType").value;
  const text = document.getElementById("searchText").value.trim();
  const list = await getData(`/api/search?${type}=${encodeURIComponent(text)}`);
  const box = document.getElementById("searchResult");
  if (list.length === 0) {
    box.innerHTML = '<p class="empty">No patient found</p>';
    return;
  }
  box.innerHTML = list.map(p => `
    <div class="item">#${p.id} <b>${safe(p.name)}</b>, age ${p.age}, ${safe(p.disease)}
      <span class="badge ${p.status}">${p.status}</span></div>`).join("");
});

// Switch table between linked-list order and BST sorted order
document.querySelectorAll(".tab").forEach(btn => {
  btn.addEventListener("click", () => {
    document.querySelectorAll(".tab").forEach(b => b.classList.remove("active"));
    btn.classList.add("active");
    currentView = btn.dataset.view;
    loadTable();
  });
});

refreshAll();
