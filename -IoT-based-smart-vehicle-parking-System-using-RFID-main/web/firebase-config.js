/*
 * CẤU HÌNH FIREBASE - THAY THẾ BẰNG THÔNG TIN CỦA BẠN!
 *
 * Cách lấy:
 * 1. Vào https://console.firebase.google.com/
 * 2. Tạo project mới (hoặc chọn project có sẵn)
 * 3. Project Settings → General → Your apps → Web App
 * 4. Copy các giá trị vào đây
 */

// Import Firebase modules
import { initializeApp } from "https://www.gstatic.com/firebasejs/11.0.1/firebase-app.js";
import {
  getDatabase,
  ref,
  set,
  get,
  update,
  remove,
  onValue,
  push,
  query,
  orderByChild,
  limitToLast
} from "https://www.gstatic.com/firebasejs/11.0.1/firebase-database.js";

// ===== THAY THẾ BẰNG CẤU HÌNH CỦA BẠN =====
const firebaseConfig = {
  apiKey: "AIzaSyXXXXXXXXXXXXXXXXXXXXXXXXXXXXX",
  authDomain: "your-project.firebaseapp.com",
  databaseURL: "https://your-project-default-rtdb.asia-southeast1.firebasedatabase.app",
  projectId: "your-project",
  storageBucket: "your-project.appspot.com",
  messagingSenderId: "000000000000",
  appId: "1:000000000000:web:xxxxxxxxxxxxxxxxxxxx"
};

// Khởi tạo Firebase
const app = initializeApp(firebaseConfig);
const db = getDatabase(app);

export { db, ref, set, get, update, remove, onValue, push, query, orderByChild, limitToLast };
