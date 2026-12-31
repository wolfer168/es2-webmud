// 網頁說明書（server/help_book.js、web/help_book.js）：內容整理、分頁與連結。設計文件：docs/WEB_HELP_BOOK.md
import assert from 'node:assert/strict';
import path from 'node:path';
import {fileURLToPath} from 'node:url';
import {commandHelpText,loadHelpBook} from '../server/help_book.js';
import {buildBook,linkify,paginate,textRows} from '../web/help_book.js';

const mudlib=path.join(path.dirname(fileURLToPath(import.meta.url)),'..','source','upstream','mudlib');
const data=await loadHelpBook(mudlib);

assert.equal(commandHelpText('int main(){}\nint help(object me)\n{\n    write(@HELP\n指令格式 : a\nHELP\n    );\n}'),'指令格式 : a');
assert.equal(commandHelpText('int main(){}'),'');

// 玩家看不到的說明不能進書裡。
assert.ok(!data.topics.some(t=>t.id==='home_help'||t.id==='wizard_help'));
assert.ok(!data.commands.some(c=>c.id==='webhud'||c.id==='shutdown'));
assert.ok(data.commands.some(c=>c.id==='look'));

const book=buildBook(data);
// 每個主題剛好出現一次，目錄與內文一致。
assert.equal(new Set(book.chapters.map(c=>c.id)).size,book.chapters.length);
for(const t of data.topics)if(t.id!=='topics')assert.ok(book.ids.has(t.id),t.id);
assert.deepEqual(book.catalog.flatMap(s=>s.ids),book.chapters.map(c=>c.id));
assert.equal(book.catalog[0].title,'新手入門');
assert.equal(book.names.get('fighter.tiger'),'虎刀門');

// 分頁不漏行、不超過一頁的行數。
for(const c of book.chapters){
  const rows=textRows(c.text),pages=paginate(rows,24);
  assert.ok(pages.every(p=>p.rows.length<=24),c.id);
  assert.deepEqual(pages.flatMap(p=>p.rows).map(r=>r.text).filter(Boolean),rows.map(r=>r.text).filter(Boolean),c.id);
}

assert.match(linkify('相關參考：help tiger force',book.ids),/data-hb-go="tiger_force">tiger force</);
assert.match(linkify('  fighter.tiger    虎刀門',book.ids),/data-hb-go="fighter.tiger"/);
assert.ok(!linkify('help <技能>',book.ids).includes('<a'));
assert.ok(linkify('<b>',book.ids).startsWith('&lt;b&gt;'));
console.log('help book ok',book.chapters.length);
