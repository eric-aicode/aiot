const fs = require('fs');
const path = require('path');
const zlib = require('zlib');

const rootDir = path.resolve(__dirname, '..');
const projDir = path.join(rootDir, 'Project_10SecChallenge');
const htmlSrcPath = path.join(projDir, 'webpage_src.html');
const webpageHPath = path.join(projDir, 'webpage.h');
const vocabSrcPath = path.join(projDir, 'vocab_2000.h');
const vocabGzHPath = path.join(projDir, 'vocab_2000_gz.h');

function formatHexArray(buf, perLine = 16) {
  const lines = [];
  for (let i = 0; i < buf.length; i += perLine) {
    const chunk = [];
    for (let j = i; j < Math.min(i + perLine, buf.length); j++) {
      chunk.push('0x' + buf[j].toString(16).padStart(2, '0'));
    }
    lines.push('  ' + chunk.join(', '));
  }
  return lines.join(',\n');
}

// 1. Validate & Gzip webpage_src.html -> webpage.h
const html = fs.readFileSync(htmlSrcPath, 'utf8');
const scriptMatch = html.match(/<script>([\s\S]*?)<\/script>/);
if (!scriptMatch) {
  throw new Error('找不到 <script> 區塊於 webpage_src.html');
}
new Function(scriptMatch[1]);
console.log(`  ✔ JS 語法驗證通過 (Script 長度: ${scriptMatch[1].length} 字元)`);

const htmlBuf = Buffer.from(html, 'utf8');
const htmlGz = zlib.gzipSync(htmlBuf, { level: 9 });
const webpageHeader = `#ifndef WEBPAGE_H
#define WEBPAGE_H

#include <Arduino.h>

// 由 tools/pack_assets.js 自動從 webpage_src.html 壓縮產生 (請編輯 webpage_src.html)
// 原始大小: ${htmlBuf.length} bytes -> Gzip 壓縮後: ${htmlGz.length} bytes (${((htmlGz.length / htmlBuf.length) * 100).toFixed(1)}%)
const uint32_t PAGE_HTML_GZ_LEN = ${htmlGz.length};
const uint8_t PAGE_HTML_GZ[] PROGMEM = {
${formatHexArray(htmlGz)}
};

#endif
`;
fs.writeFileSync(webpageHPath, webpageHeader, 'utf8');
console.log(
  `  ✔ webpage.h Gzip 完成: ${(htmlBuf.length / 1024).toFixed(1)} KB -> ${(htmlGz.length / 1024).toFixed(1)} KB (省下 ${(((1 - htmlGz.length / htmlBuf.length) * 100)).toFixed(1)}%)`
);

// 2. Validate & Gzip vocab_2000.h -> vocab_2000_gz.h
if (fs.existsSync(vocabSrcPath)) {
  const vocabSrc = fs.readFileSync(vocabSrcPath, 'utf8');
  const a = vocabSrc.indexOf('vocab(');
  const b = vocabSrc.lastIndexOf(')vocab');
  if (a < 0 || b < 0) {
    throw new Error('無法解析 vocab_2000.h 的 R"vocab(...)vocab" 內容');
  }
  const vocabText = vocabSrc.slice(a + 6, b);
  const lineCount = vocabText.split(/\r?\n/).filter(Boolean).length;
  const vocabBuf = Buffer.from(vocabText, 'utf8');
  const vocabGz = zlib.gzipSync(vocabBuf, { level: 9 });
  const vocabGzHeader = `#ifndef VOCAB_2000_GZ_H
#define VOCAB_2000_GZ_H

#include <Arduino.h>

// 由 tools/pack_assets.js 自動從 vocab_2000.h 壓縮產生 (共 ${lineCount} 字)
// 原始大小: ${vocabBuf.length} bytes -> Gzip 壓縮後: ${vocabGz.length} bytes (${((vocabGz.length / vocabBuf.length) * 100).toFixed(1)}%)
const uint32_t VOCAB_2000_GZ_LEN = ${vocabGz.length};
const uint8_t VOCAB_2000_GZ[] PROGMEM = {
${formatHexArray(vocabGz)}
};

#endif
`;
  fs.writeFileSync(vocabGzHPath, vocabGzHeader, 'utf8');
  console.log(
    `  ✔ vocab_2000_gz.h Gzip 完成 (${lineCount} 字): ${(vocabBuf.length / 1024).toFixed(1)} KB -> ${(vocabGz.length / 1024).toFixed(1)} KB (省下 ${(((1 - vocabGz.length / vocabBuf.length) * 100)).toFixed(1)}%)`
  );
}
