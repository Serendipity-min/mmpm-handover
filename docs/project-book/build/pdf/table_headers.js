// Paged.js 将跨页表重建为独立的 table。排入续页首行时补上原表头，让表头参与余量计算。
class RepeatTableHeaders extends Paged.Handler {
  renderNode(rendered, source) {
    const table = rendered.parentElement?.closest('table[data-split-from]');
    if (!table || table.tHead) return;
    const head = source.parentElement?.closest('table')?.tHead;
    if (!head) return;
    const copy = head.cloneNode(true);
    for (const element of [copy, ...copy.querySelectorAll('*')]) {
      element.removeAttribute('data-ref');
      element.removeAttribute('id');
    }
    table.prepend(copy);
  }
}

Paged.registerHandlers(RepeatTableHeaders);
