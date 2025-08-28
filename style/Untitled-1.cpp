<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="UTF-8">
  <title>Perpustakaan Kampus</title>
  <style>
    body {
      font-family: Arial, sans-serif;
      background: linear-gradient(to right, #4a148c, #000);
      color: #fff;
      padding: 20px;
    }

    h1 {
      text-align: center;
    }

    .form-group {
      margin: 10px 0;
    }

    input, button {
      padding: 8px;
      margin-right: 5px;
      border: none;
      border-radius: 4px;
    }

    button {
      background-color: #7e57c2;
      color: white;
      cursor: pointer;
    }

    button:hover {
      background-color: #9575cd;
    }

    .buku-list {
      margin-top: 20px;
      background: #1a1a1a;
      padding: 15px;
      border-radius: 8px;
    }

    .buku-item {
      margin: 5px 0;
      padding: 8px;
      border-bottom: 1px solid #555;
    }
  </style>
</head>
<body>

<h1>📚 Sistem Peminjaman Buku</h1>

<div class="form-group">
  <input type="text" id="judulInput" placeholder="Judul Buku">
  <button onclick="tambahBuku()">Tambah Buku</button>
</div>

<div class="form-group">
  <input type="number" id="pinjamIndex" placeholder="Index Buku">
  <input type="text" id="peminjamInput" placeholder="Nama Peminjam">
  <button onclick="pinjamBuku()">Pinjam</button>
</div>

<div class="form-group">
  <input type="number" id="kembaliIndex" placeholder="Index Buku">
  <button onclick="kembalikanBuku()">Kembalikan</button>
</div>

<div class="buku-list" id="daftarBuku">
  <!-- List buku muncul di sini -->
</div>

<script>
  const MAX_BUKU = 10;
  const perpustakaan = Array(MAX_BUKU).fill().map(() => ({
    judul: "-",
    peminjam: "",
    dipinjam: false
  }));

  function renderBuku() {
    const daftar = document.getElementById('daftarBuku');
    daftar.innerHTML = "<h3>📖 Daftar Buku:</h3>";
    perpustakaan.forEach((buku, index) => {
      if (buku.judul !== "-") {
        daftar.innerHTML += `
          <div class="buku-item">
            ${index}. ${buku.judul} 
            [${buku.dipinjam ? "Dipinjam oleh: " + buku.peminjam : "Tersedia"}]
          </div>
        `;
      }
    });
  }

  function tambahBuku() {
    const judul = document.getElementById('judulInput').value.trim();
    if (judul === "") return alert("❗ Judul tidak boleh kosong.");

    for (let i = 0; i < MAX_BUKU; i++) {
      if (perpustakaan[i].judul === "-") {
        perpustakaan[i].judul = judul;
        perpustakaan[i].dipinjam = false;
        perpustakaan[i].peminjam = "";
        alert("✅ Buku ditambahkan di indeks " + i);
        renderBuku();
        return;
      }
    }
    alert("❌ Perpustakaan penuh!");
  }

  function pinjamBuku() {
    const idx = parseInt(document.getElementById('pinjamIndex').value);
    const nama = document.getElementById('peminjamInput').value.trim();

    if (isNaN(idx) || idx < 0 || idx >= MAX_BUKU || perpustakaan[idx].judul === "-") {
      return alert("❌ Indeks tidak valid.");
    }

    if (perpustakaan[idx].dipinjam) {
      alert("❌ Sudah dipinjam oleh " + perpustakaan[idx].peminjam);
    } else {
      if (nama === "") return alert("❗ Nama peminjam tidak boleh kosong.");
      perpustakaan[idx].dipinjam = true;
      perpustakaan[idx].peminjam = nama;
      alert("✅ Buku berhasil dipinjam.");
    }
    renderBuku();
  }

  function kembalikanBuku() {
    const idx = parseInt(document.getElementById('kembaliIndex').value);
    if (isNaN(idx) || idx < 0 || idx >= MAX_BUKU || perpustakaan[idx].judul === "-") {
      return alert("❌ Indeks tidak valid.");
    }

    if (perpustakaan[idx].dipinjam) {
      alert(`📗 Buku "${perpustakaan[idx].judul}" dikembalikan oleh ${perpustakaan[idx].peminjam}`);
      perpustakaan[idx].dipinjam = false;
      perpustakaan[idx].peminjam = "";
    } else {
      alert("❗ Buku belum dipinjam.");
    }
    renderBuku();
  }

  // Render awal
  renderBuku();
</script>

</body>
</html>
