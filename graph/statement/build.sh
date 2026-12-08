#!/bin/bash
# Builds statement-*.pdf from statement-*.md (pandoc -> HTML with MathML -> Chromium PDF).
set -e
cd "$(dirname "$0")"
for lang in ${LANGS:-fa en}; do
  pandoc "statement-$lang.md" -s --mathml --css style.css -o "statement-$lang.html"
  node -e "
const { chromium } = require('playwright');
(async () => {
  const b = await chromium.launch();
  const p = await b.newPage();
  await p.goto('file://' + process.cwd() + '/statement-$lang.html', { waitUntil: 'networkidle' });
  await p.pdf({ path: 'statement-$lang.pdf', format: 'A4', printBackground: true, margin: { top: '16mm', bottom: '16mm', left: '14mm', right: '14mm' } });
  await b.close();
})();"
done
