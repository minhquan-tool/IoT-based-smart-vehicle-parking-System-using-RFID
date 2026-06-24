/*
 * APP.JS - Quản lý bãi xe thông minh (Supabase)
 * CRUD thẻ RFID + Real-time monitoring
 */

// ===== SUPABASE CLIENT =====
const supabaseUrl = SUPABASE_URL;
const supabaseKey = SUPABASE_KEY;

// ===== DOM ELEMENTS =====
const cardForm = document.getElementById("cardForm");
const formTitle = document.getElementById("formTitle");
const uidInput = document.getElementById("uid");
const btnSave = document.getElementById("btnSave");
const btnCancel = document.getElementById("btnCancel");
const tableBody = document.getElementById("tableBody");
const logBody = document.getElementById("logBody");
const searchInput = document.getElementById("searchInput");
const btnRefresh = document.getElementById("btnRefresh");
const totalCardsEl = document.getElementById("totalCards");
const freeSpotsEl = document.getElementById("freeSpots");
const lastScanCard = document.getElementById("lastScanCard");
const lastScanEl = document.getElementById("lastScan");

// ===== STATE =====
let allCards = [];
let isEditMode = false;
let currentEditUid = null;

// ===== SUPABASE HELPER =====
async function supabaseGet(table, query = "") {
  const url = `${supabaseUrl}/rest/v1/${table}?${query}`;
  const res = await fetch(url, {
    headers: {
      "apikey": supabaseKey,
      "Authorization": `Bearer ${supabaseKey}`,
      "Content-Type": "application/json"
    }
  });
  if (!res.ok) throw new Error(await res.text());
  return res.json();
}

async function supabasePost(table, data) {
  const url = `${supabaseUrl}/rest/v1/${table}`;
  const res = await fetch(url, {
    method: "POST",
    headers: {
      "apikey": supabaseKey,
      "Authorization": `Bearer ${supabaseKey}`,
      "Content-Type": "application/json",
      "Prefer": "return=representation"
    },
    body: JSON.stringify(data)
  });
  if (!res.ok) throw new Error(await res.text());
  return res.json();
}

async function supabasePatch(table, matchColumn, matchValue, data) {
  const url = `${supabaseUrl}/rest/v1/${table}?${matchColumn}=eq.${encodeURIComponent(matchValue)}`;
  const res = await fetch(url, {
    method: "PATCH",
    headers: {
      "apikey": supabaseKey,
      "Authorization": `Bearer ${supabaseKey}`,
      "Content-Type": "application/json",
      "Prefer": "return=representation"
    },
    body: JSON.stringify(data)
  });
  if (!res.ok) throw new Error(await res.text());
}

async function supabaseDelete(table, matchColumn, matchValue) {
  const url = `${supabaseUrl}/rest/v1/${table}?${matchColumn}=eq.${encodeURIComponent(matchValue)}`;
  const res = await fetch(url, {
    method: "DELETE",
    headers: {
      "apikey": supabaseKey,
      "Authorization": `Bearer ${supabaseKey}`
    }
  });
  if (!res.ok) throw new Error(await res.text());
}

// ===== FORMAT =====
function formatDate(dateStr) {
  if (!dateStr) return "-";
  const d = new Date(dateStr);
  return `${String(d.getDate()).padStart(2,"0")}/${String(d.getMonth()+1).padStart(2,"0")}/${d.getFullYear()}`;
}

function formatDateTime(iso) {
  if (!iso) return "-";
  const d = new Date(iso);
  return `${String(d.getHours()).padStart(2,"0")}:${String(d.getMinutes()).padStart(2,"0")} ${String(d.getDate()).padStart(2,"0")}/${String(d.getMonth()+1).padStart(2,"0")}`;
}

function vehicleBadge(type) {
  if (!type) return "-";
  const cls = type.includes("máy") ? "moto" : type.includes("đạp") ? "ebike" : "car";
  return `<span class="badge badge-${cls}">${type}</span>`;
}

// ===== LOAD DATA =====
async function loadCards() {
  try {
    allCards = await supabaseGet("cards", "select=*&order=created_at.desc");
    totalCardsEl.textContent = allCards.length;
    renderTable(allCards);
  } catch (err) {
    console.error("Loi load cards:", err);
  }
}

async function loadParking() {
  try {
    const spots = await supabaseGet("parking_spots", "select=*&order=spot_number");
    let free = 6;
    spots.forEach(s => { if (s.occupied) free--; });
    freeSpotsEl.textContent = free;
  } catch (err) { /* ignore */ }
}

async function loadLogs() {
  try {
    const logs = await supabaseGet("scan_logs", "select=*&order=created_at.desc&limit=50");
    renderLogs(logs);
  } catch (err) { /* ignore */ }
}

async function loadLastScan() {
  try {
    const scans = await supabaseGet("scan_logs", "select=*&order=created_at.desc&limit=1");
    if (scans.length > 0) {
      lastScanCard.style.display = "block";
      lastScanEl.textContent = scans[0].name || "?";
    }
  } catch (err) { /* ignore */ }
}

// ===== RENDER =====
function renderTable(cards, filter = "") {
  const f = filter.toLowerCase().trim();
  const filtered = f ? cards.filter(c =>
    (c.uid || "").toLowerCase().includes(f) ||
    (c.name || "").toLowerCase().includes(f) ||
    (c.room || "").toLowerCase().includes(f) ||
    (c.block || "").toLowerCase().includes(f) ||
    (c.vehicle_type || "").toLowerCase().includes(f)
  ) : cards;

  if (filtered.length === 0) {
    tableBody.innerHTML = `<tr><td colspan="9" class="empty">Không có thẻ nào.</td></tr>`;
    return;
  }

  tableBody.innerHTML = filtered.map(c => `
    <tr>
      <td><code>${(c.uid || "").toUpperCase()}</code></td>
      <td><strong>${c.name || "-"}</strong></td>
      <td>${formatDate(c.dob)}</td>
      <td>${c.address || "-"}</td>
      <td>${c.room || "-"}</td>
      <td>${c.block || "-"}</td>
      <td>${vehicleBadge(c.vehicle_type)}</td>
      <td><strong>Vị trí ${c.parking_spot || "?"}</strong></td>
      <td>
        <button class="btn btn-edit" onclick="window.editCard('${c.uid}')">✏️ Sửa</button>
        <button class="btn btn-danger" onclick="window.deleteCard('${c.uid}')">🗑️ Xóa</button>
      </td>
    </tr>
  `).join("");
}

function renderLogs(logs) {
  if (!logs || logs.length === 0) {
    logBody.innerHTML = `<tr><td colspan="6" class="empty">Chưa có lịch sử quét thẻ.</td></tr>`;
    return;
  }
  logBody.innerHTML = logs.map(l => `
    <tr>
      <td>${formatDateTime(l.created_at)}</td>
      <td><code>${(l.uid || "").toUpperCase()}</code></td>
      <td><strong>${l.name || "?"}</strong></td>
      <td>${l.vehicle_type || "-"}</td>
      <td>Vị trí ${l.parking_spot || "?"}</td>
      <td>${l.action === "IN" ? "🟢 VÀO" : l.action === "OUT" ? "🔴 RA" : "❓"}</td>
    </tr>
  `).join("");
}

// ===== CRUD =====
cardForm.addEventListener("submit", async (e) => {
  e.preventDefault();

  const uid = uidInput.value.trim().toLowerCase().replace(/\s/g, "");
  const name = document.getElementById("name").value.trim();
  const dob = document.getElementById("dob").value;
  const address = document.getElementById("address").value.trim();
  const room = document.getElementById("room").value.trim();
  const block = document.getElementById("block").value;
  const vehicleType = document.getElementById("vehicleType").value;
  const parkingSpot = document.getElementById("parkingSpot").value;

  if (!uid || !name) return alert("Vui lòng điền UID và Họ Tên!");

  const cardData = {
    uid, name, dob, address, room, block,
    vehicle_type: vehicleType,
    parking_spot: parkingSpot || null,
    updated_at: new Date().toISOString()
  };

  try {
    if (isEditMode) {
      await supabasePatch("cards", "uid", currentEditUid, cardData);
      alert("✅ Đã cập nhật thẻ!");
    } else {
      // Kiểm tra trùng
      const exist = await supabaseGet("cards", `uid=eq.${uid}`);
      if (exist.length > 0) return alert(`UID "${uid.toUpperCase()}" đã tồn tại!`);

      cardData.created_at = new Date().toISOString();
      await supabasePost("cards", cardData);
      alert("✅ Đã thêm thẻ mới!");
    }
    resetForm();
    loadCards();
  } catch (err) {
    alert("❌ Lỗi: " + err.message);
  }
});

window.editCard = async function(uid) {
  try {
    const cards = await supabaseGet("cards", `uid=eq.${uid}`);
    if (cards.length === 0) return;
    const card = cards[0];

    isEditMode = true;
    currentEditUid = uid;
    formTitle.textContent = "✏️ Sửa Thẻ: " + uid.toUpperCase();
    uidInput.value = uid.toUpperCase();
    document.getElementById("name").value = card.name || "";
    document.getElementById("dob").value = card.dob || "";
    document.getElementById("address").value = card.address || "";
    document.getElementById("room").value = card.room || "";
    document.getElementById("block").value = card.block || "";
    document.getElementById("vehicleType").value = card.vehicle_type || "";
    document.getElementById("parkingSpot").value = card.parking_spot || "";
    btnSave.textContent = "💾 Cập Nhật";
    btnCancel.style.display = "inline-block";
    document.querySelector(".form-card").scrollIntoView({ behavior: "smooth" });
  } catch (err) {
    alert("Lỗi: " + err.message);
  }
};

window.deleteCard = async function(uid) {
  const card = allCards.find(c => c.uid === uid);
  if (!confirm(`Xóa thẻ:\nUID: ${uid.toUpperCase()}\nTên: ${card?.name}\n\nKhông thể hoàn tác!`)) return;

  try {
    await supabaseDelete("cards", "uid", uid);
    alert("🗑️ Đã xóa!");
    if (isEditMode && currentEditUid === uid) resetForm();
    loadCards();
  } catch (err) {
    alert("❌ Lỗi: " + err.message);
  }
};

btnCancel.addEventListener("click", resetForm);
function resetForm() {
  isEditMode = false; currentEditUid = null;
  cardForm.reset();
  formTitle.textContent = "➕ Thêm Thẻ Mới";
  btnSave.textContent = "💾 Lưu Thẻ";
  btnCancel.style.display = "none";
}

// ===== SEARCH + REFRESH =====
searchInput.addEventListener("input", () => renderTable(allCards, searchInput.value));
btnRefresh.addEventListener("click", () => {
  searchInput.value = "";
  loadCards();
  loadParking();
  loadLastScan();
});

// ===== AUTO-REFRESH (polling) =====
setInterval(() => {
  loadCards();
  loadParking();
  loadLogs();
  loadLastScan();
}, 5000);

// ===== STARTUP =====
console.log("🚗 Bai Xe Supabase - San sang!");
loadCards();
loadParking();
loadLogs();
loadLastScan();
