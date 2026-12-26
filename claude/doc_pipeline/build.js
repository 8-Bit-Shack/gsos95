const fs = require('fs');
const {
  Document, Packer, Paragraph, TextRun, ImageRun, Table, TableRow, TableCell, WidthType, ShadingType,
  BorderStyle, AlignmentType, HeadingLevel, PageBreak, Header, Footer, PageNumber, NumberFormat,
  LevelFormat, Bookmark, InternalHyperlink, PositionalTab, TabStopType, PositionalTabAlignment, PositionalTabRelativeTo,
  PositionalTabLeader, HorizontalPositionRelativeFrom, VerticalPositionRelativeFrom, TableLayoutType,
  VerticalAlign, SectionType,
} = require('docx');

const PAGES = fs.existsSync('pages.json') ? JSON.parse(fs.readFileSync('pages.json')) : {};
const FONT = 'Calibri';
const NAVY = '000088', TEAL = '008888', ORANGE = 'F28C00', INK = '1F2430', MUTED = '5B6475';
const LIGHT = 'EAF5F5', ZEBRA = 'F5F8FA', LINE = 'C9D3DD';
const CONTENT_W = 9638; // A4 width minus 2 x 2cm margins

const FIGFILES = ['01_boot_screen', '02_desktop', '15_shutdown', '16_safe_off', '03_start_menu', '04_my_computer',
  '05_details_view', '06_context_menu', '08_copy_progress', '07_properties', '09_recycle_bin', '20_accessory',
  '19_minesweeper', '10_control_panel', '11_display', '13_open_dialog', '12_network', '14_browser',
  '17_bbs_phonebook', '18_terminal'];

// ---------------- parse markdown ----------------
const VER = '2.18.0', BUILD = 'v2.4.12';
let pendingSrc = null;
const md = fs.readFileSync('manual.md', 'utf8').split('\n');
const blocks = [];
let i = 0;
while (i < md.length) {
  const l = md[i];
  if (!l.trim()) { i++; continue; }
  if (l.startsWith('# ')) { i++; continue; }                 // title (on cover)
  if (/^Nov \d+, 2026/.test(l)) { i++; continue; }          // byline
  if (l.startsWith('## ')) { blocks.push({ t: 'h1', s: l.slice(3) }); i++; continue; }
  if (l.startsWith('### ')) { blocks.push({ t: 'h2', s: l.slice(4) }); i++; continue; }
  if (l.startsWith('<img')) { pendingSrc = (l.match(/src="([^"]+)"/) || [])[1]; i++; continue; }
  if (/^\*Figure \d+:/.test(l)) { blocks.push({ t: 'cap', s: l.replace(/^\*|\*$/g, ''), src: pendingSrc }); pendingSrc = null; i++; continue; }
  if (l.startsWith('> ')) { blocks.push({ t: 'quote', s: l.slice(2) }); i++; continue; }
  if (l.startsWith('|')) {
    const rows = [];
    while (i < md.length && md[i].startsWith('|')) {
      if (!/^\|[-| :]+\|$/.test(md[i])) rows.push(md[i].slice(1, -1).split(/(?<!\\)\|/).map(c => c.trim()));
      i++;
    }
    blocks.push({ t: 'table', rows }); continue;
  }
  if (/^\d+\.\s/.test(l)) {
    const items = [];
    while (i < md.length && (/^\d+\.\s/.test(md[i]) || !md[i].trim())) {
      if (md[i].trim()) items.push(md[i].replace(/^\d+\.\s+/, ''));
      i++;
      if (i < md.length && !md[i].trim() && !(i + 1 < md.length && /^\d+\.\s/.test(md[i + 1]))) break;
    }
    blocks.push({ t: 'ol', items }); continue;
  }
  if (l.startsWith('- ')) {
    const items = [];
    while (i < md.length && md[i].startsWith('- ')) { items.push(md[i].slice(2)); i++; }
    blocks.push({ t: 'ul', items }); continue;
  }
  blocks.push({ t: 'p', s: l }); i++;
}

// ---------------- inline ----------------
const MONO = /(\*:[A-Za-z0-9.:]+:?|about:[^\s,)]*|GSOS95[A-Za-z0-9_]*\.(?:hdv|INIT|PREFS|NET|BIN)|SYSTEM:[A-Za-z0-9.:]+|(?:telnet|irc|gopher):\/\/[^\s,)]*|ATDThost:port|\bATH\b|\+\+\+|RECYCLED|BASIC\.SYSTEM|C1\/0002|N:TCP:\/\/|card = "uthernet2")/g;
function unesc(s) { return s.replace(/\\([\\`*_{}\[\]()#+\-.!>|])/g, '$1'); }
function runs(s, base = {}) {
  const out = [];
  s = s.replace(/\\\*/g, '\u0001');
  const parts = s.split(/(\*\*[^*]+\*\*|\*[^*]+\*)/);
  for (const p of parts) {
    if (!p) continue;
    let opts = { ...base }, txt = p;
    if (p.startsWith('**') && p.endsWith('**')) { opts.bold = true; txt = p.slice(2, -2); }
    else if (p.startsWith('*') && p.endsWith('*') && p.length > 2) { opts.italics = true; txt = p.slice(1, -1); }
    txt = unesc(txt).replace(/\u0001/g, '*');
    const segs = txt.split(MONO);
    segs.forEach((seg, k) => {
      if (!seg) return;
      if (k % 2 === 1) out.push(new TextRun({ text: seg, ...opts, font: 'Consolas', size: (opts.size || 21) - 1, color: opts.color || NAVY, shading: opts.noShade ? undefined : { type: ShadingType.CLEAR, fill: 'EEF1F6', color: 'auto' } }));
      else out.push(new TextRun({ text: seg, ...opts }));
    });
  }
  return out;
}

// ---------------- builders ----------------
const body = [];
const toc = [];      // {lvl, text, id}
const figs = [];     // {n, text, id}
let ch = 0, sec = 0, fig = 0, olInst = 0, pendingImg = null;

const P = (children, o = {}) => new Paragraph({ children, spacing: { after: 120, line: 288 }, ...o });

function chapterHeading(s) {
  ch++; sec = 0;
  const m = s.match(/^(\d+)\.\s+(.*)$/);
  const title = m ? m[2] : s;
  const id = `ch${ch}`;
  toc.push({ lvl: 1, text: title, num: String(ch), id });
  body.push(new Paragraph({
    pageBreakBefore: true, spacing: { before: 0, after: 0 },
    children: [new TextRun({ text: String(ch).padStart(2, '0'), font: FONT, size: 96, bold: true, color: TEAL })],
  }));
  body.push(new Paragraph({
    heading: HeadingLevel.HEADING_1,
    children: [new Bookmark({ id, children: [new TextRun({ text: title })] })],
  }));
  body.push(new Paragraph({
    spacing: { after: 240 },
    border: { top: { style: BorderStyle.SINGLE, size: 24, color: ORANGE, space: 1 } },
    indent: { right: CONTENT_W - 1700 }, children: [],
  }));
}
function sectionHeading(s) {
  sec++;
  const id = `s${ch}_${sec}`;
  toc.push({ lvl: 2, text: s, num: `${ch}.${sec}`, id });
  body.push(new Paragraph({
    heading: HeadingLevel.HEADING_2,
    children: [new Bookmark({ id, children: [
      new TextRun({ text: `${ch}.${sec}  `, color: ORANGE }),
      new TextRun({ text: s }),
    ] })],
  }));
}

function table(rows) {
  const ncol = rows[0].length;
  // proportional widths from content length
  const len = Array(ncol).fill(0);
  rows.forEach(r => r.forEach((c, k) => { len[k] = Math.max(len[k], /^!\[\]\(/.test(c) ? 6 : Math.min(unesc(c).replace(/\*/g, '').length, 60)); }));
  let tot = len.reduce((a, b) => a + b, 0);
  let widths = len.map(v => Math.max(1300, Math.round(CONTENT_W * v / tot)));
  const sum = widths.reduce((a, b) => a + b, 0);
  widths = widths.map(w => Math.round(w * CONTENT_W / sum));
  widths[ncol - 1] += CONTENT_W - widths.reduce((a, b) => a + b, 0);
  const nb = { style: BorderStyle.NONE, size: 0, color: 'FFFFFF' };
  const trs = rows.map((r, ri) => new TableRow({
    tableHeader: ri === 0, cantSplit: true,
    children: r.map((c, k) => new TableCell({
      width: { size: widths[k], type: WidthType.DXA },
      shading: { type: ShadingType.CLEAR, color: 'auto', fill: ri === 0 ? NAVY : (ri % 2 ? 'FFFFFF' : ZEBRA) },
      margins: { top: 70, bottom: 70, left: 120, right: 120 },
      borders: { top: nb, left: nb, right: nb, bottom: { style: BorderStyle.SINGLE, size: 4, color: ri === 0 ? NAVY : LINE } },
      verticalAlign: VerticalAlign.CENTER,
      children: [new Paragraph({ spacing: /^!\[\]\(/.test(c) ? { after: 0 } : { after: 0, line: 264 }, children: ri === 0 ? runs(c, { bold: true, color: 'FFFFFF', size: 20 }) : cellRuns(c) })],
    })),
  }));
  body.push(new Table({ width: { size: CONTENT_W, type: WidthType.DXA }, columnWidths: widths, rows: trs, layout: TableLayoutType.FIXED }));
  body.push(new Paragraph({ spacing: { after: 160 }, children: [] }));
}

function cellRuns(c) {
  const m = c.match(/^!\[\]\((.+)\)$/);
  if (!m) return runs(c, { size: 20 });
  return [new ImageRun({ type: 'png', data: fs.readFileSync(m[1]), transformation: { width: 27, height: 27 } })];
}

function callout(s) {
  const nb = { style: BorderStyle.NONE, size: 0, color: 'FFFFFF' };
  body.push(new Table({
    width: { size: CONTENT_W, type: WidthType.DXA }, columnWidths: [CONTENT_W],
    rows: [new TableRow({ children: [new TableCell({
      width: { size: CONTENT_W, type: WidthType.DXA },
      shading: { type: ShadingType.CLEAR, color: 'auto', fill: 'FFF3E0' },
      margins: { top: 140, bottom: 140, left: 220, right: 220 },
      borders: { top: nb, right: nb, bottom: nb, left: { style: BorderStyle.SINGLE, size: 36, color: ORANGE } },
      children: [new Paragraph({ spacing: { after: 0, line: 276 }, children: runs(s) })],
    })] })],
  }));
  body.push(new Paragraph({ spacing: { after: 160 }, children: [] }));
}

function figure(capText, src) {
  fig++;
  const file = src;
  const buf = fs.readFileSync(file);
  const w = buf.readUInt32BE(16), h = buf.readUInt32BE(20);
  const dw = 520, dh = Math.round(dw * h / w);
  const id = `fig${fig}`;
  const m = capText.match(/^Figure (\d+):\s*(.*)$/);
  const txt = m ? m[2] : capText;
  figs.push({ n: fig, text: txt, id });
  const nb = { style: BorderStyle.NONE, size: 0, color: 'FFFFFF' };
  body.push(new Table({
    width: { size: CONTENT_W, type: WidthType.DXA }, columnWidths: [CONTENT_W],
    rows: [new TableRow({ cantSplit: true, children: [new TableCell({
      width: { size: CONTENT_W, type: WidthType.DXA },
      shading: { type: ShadingType.CLEAR, color: 'auto', fill: 'F2F5F8' },
      margins: { top: 200, bottom: 160, left: 200, right: 200 },
      borders: { top: nb, left: nb, right: nb, bottom: { style: BorderStyle.SINGLE, size: 12, color: TEAL } },
      children: [
        new Paragraph({ alignment: AlignmentType.CENTER, spacing: { after: 140 }, keepNext: true,
          children: [new ImageRun({ type: 'png', data: buf, transformation: { width: dw, height: dh },
            altText: { title: txt, description: txt, name: id } })] }),
        new Paragraph({ alignment: AlignmentType.CENTER, spacing: { after: 0 }, children: [
          new Bookmark({ id, children: [new TextRun({ text: `Figure ${fig}`, bold: true, color: TEAL, size: 19 })] }),
          new TextRun({ text: `   ${unesc(txt)}`, italics: true, color: MUTED, size: 19 }),
        ] }),
      ],
    })] })],
  }));
  body.push(new Paragraph({ spacing: { after: 200 }, children: [] }));
}

for (let b = 0; b < blocks.length; b++) {
  const k = blocks[b];
  if (k.t === 'h1') chapterHeading(k.s);
  else if (k.t === 'h2') sectionHeading(k.s);
  else if (k.t === 'p') body.push(P(runs(k.s)));
  else if (k.t === 'quote') callout(k.s);
  else if (k.t === 'table') table(k.rows);
  else if (k.t === 'ul') k.items.forEach(it => body.push(new Paragraph({ numbering: { reference: 'bul', level: 0 }, spacing: { after: 80, line: 276 }, children: runs(it) })));
  else if (k.t === 'ol') { olInst++; k.items.forEach(it => body.push(new Paragraph({ numbering: { reference: 'num', level: 0, instance: olInst }, spacing: { after: 80, line: 276 }, children: runs(it) }))); }
  else if (k.t === 'img') { /* paired with next caption */ }
  else if (k.t === 'cap') figure(k.s, k.src);
}

// ---------------- front matter ----------------
function pg(id) { return PAGES[id] !== undefined ? String(PAGES[id]) : '00'; }
function frontTitle(text) {
  return [
    new Paragraph({ spacing: { before: 0, after: 60 }, children: [new TextRun({ text, font: FONT, size: 56, bold: true, color: NAVY })] }),
    new Paragraph({ spacing: { after: 360 }, border: { top: { style: BorderStyle.SINGLE, size: 24, color: ORANGE, space: 1 } }, indent: { right: CONTENT_W - 1700 }, children: [] }),
  ];
}
const front = [...frontTitle('Contents')];
toc.forEach(e => {
  const top = e.lvl === 1;
  front.push(new Paragraph({
    spacing: { before: top ? 160 : 0, after: top ? 40 : 20 },
    indent: { left: top ? 0 : 520 },
    tabStops: [{ type: TabStopType.LEFT, position: top ? 600 : 1120 }, { type: TabStopType.RIGHT, position: CONTENT_W, leader: top ? 'none' : 'dot' }],
    keepNext: top,
    children: [new InternalHyperlink({ anchor: e.id, children: [
      new TextRun({ text: top ? `${e.num.padStart(2, '0')}\t` : `${e.num}\t`, bold: top, color: top ? TEAL : ORANGE, size: top ? 22 : 19 }),
      new TextRun({ text: e.text, bold: top, color: top ? NAVY : INK, size: top ? 22 : 19 }),
      new TextRun({ text: '	', size: top ? 22 : 19 }),
      new TextRun({ text: pg(e.id), bold: top, color: top ? NAVY : MUTED, size: top ? 22 : 19 }),
    ] })],
  }));
});
front.push(new Paragraph({ children: [new PageBreak()] }));
front.push(...frontTitle('List of Figures'));
figs.forEach(f => {
  front.push(new Paragraph({
    spacing: { after: 70 },
    tabStops: [{ type: TabStopType.LEFT, position: 1050 }, { type: TabStopType.RIGHT, position: CONTENT_W, leader: 'dot' }],
    children: [new InternalHyperlink({ anchor: f.id, children: [
      new TextRun({ text: `Figure ${f.n}`, bold: true, color: TEAL, size: 20 }),
      new TextRun({ text: `\t${unesc(f.text)}`, color: INK, size: 20 }),
      new TextRun({ text: '\t', size: 20 }),
      new TextRun({ text: pg(f.id), color: MUTED, size: 20 }),
    ] })],
  }));
});

// ---------------- header / footer ----------------
const hdr = new Header({ children: [new Paragraph({
  tabStops: [{ type: TabStopType.RIGHT, position: CONTENT_W }],
  border: { bottom: { style: BorderStyle.SINGLE, size: 6, color: TEAL, space: 4 } },
  children: [
    new TextRun({ text: 'GS/OS95', bold: true, color: NAVY, size: 17 }),
    new TextRun({ text: '  User System Manual', color: MUTED, size: 17 }),
    new TextRun({ text: '\t' }),
    new TextRun({ text: `Version ${VER} · Build ${BUILD}`, color: MUTED, size: 17 }),
  ] })] });
const ftr = (roman) => new Footer({ children: [new Paragraph({
  tabStops: [{ type: TabStopType.RIGHT, position: CONTENT_W }],
  children: [
    new TextRun({ text: 'Apple IIgs Edition', color: MUTED, size: 16 }),
    new TextRun({ text: '\t' }),
    new TextRun({ children: [PageNumber.CURRENT], bold: true, color: 'FFFFFF', size: 18, shading: { type: ShadingType.CLEAR, color: 'auto', fill: TEAL } }),
  ] })] });

const margins = { top: 1300, bottom: 1200, left: 1134, right: 1134, header: 600, footer: 560 };
const cover = fs.readFileSync('out/cover.png');

const doc = new Document({
  creator: 'Marc Golombeck', title: `GS/OS95 User System Manual — Build ${BUILD}`,
  description: `User manual for GS/OS95 version ${VER} (Build ${BUILD}) for the Apple IIgs`,
  styles: {
    default: { document: { run: { font: FONT, size: 21, color: INK } } },
    paragraphStyles: [
      { id: 'Heading1', name: 'Heading 1', basedOn: 'Normal', next: 'Normal', quickFormat: true,
        run: { font: FONT, size: 52, bold: true, color: NAVY }, paragraph: { spacing: { before: 0, after: 80 }, keepNext: true, outlineLevel: 0 } },
      { id: 'Heading2', name: 'Heading 2', basedOn: 'Normal', next: 'Normal', quickFormat: true,
        run: { font: FONT, size: 28, bold: true, color: NAVY }, paragraph: { spacing: { before: 320, after: 120 }, keepNext: true, outlineLevel: 1 } },
    ],
  },
  numbering: { config: [
    { reference: 'bul', levels: [{ level: 0, format: LevelFormat.BULLET, text: '■', alignment: AlignmentType.LEFT,
      style: { paragraph: { indent: { left: 400, hanging: 280 } }, run: { color: TEAL, size: 14 } } }] },
    { reference: 'num', levels: [{ level: 0, format: LevelFormat.DECIMAL, text: '%1', alignment: AlignmentType.LEFT,
      style: { paragraph: { indent: { left: 440, hanging: 340 } }, run: { color: ORANGE, bold: true } } }] },
  ] },
  sections: [
    { properties: { page: { margin: { top: 0, bottom: 0, left: 0, right: 0, header: 0, footer: 0 } } },
      children: [new Paragraph({ children: [new ImageRun({ type: 'png', data: cover, transformation: { width: 794, height: 1123 },
        altText: { title: 'Cover', description: 'GS/OS95 User System Manual cover', name: 'cover' },
        floating: { horizontalPosition: { relative: HorizontalPositionRelativeFrom.PAGE, offset: 0 },
                    verticalPosition: { relative: VerticalPositionRelativeFrom.PAGE, offset: 0 }, behindDocument: true } })] })] },
    { properties: { type: SectionType.NEXT_PAGE, page: { margin: margins, pageNumbers: { start: 1, formatType: NumberFormat.LOWER_ROMAN } } },
      headers: { default: hdr }, footers: { default: ftr(true) }, children: front },
    { properties: { type: SectionType.NEXT_PAGE, page: { margin: margins, pageNumbers: { start: 1, formatType: NumberFormat.DECIMAL } } },
      headers: { default: hdr }, footers: { default: ftr(false) }, children: body },
  ],
});

fs.writeFileSync('toc.json', JSON.stringify({ toc, figs }));
Packer.toBuffer(doc).then(b => { fs.writeFileSync(`GSOS95_User_Manual_Build_${BUILD}.docx`, b); console.log('ok', toc.length, figs.length); });
