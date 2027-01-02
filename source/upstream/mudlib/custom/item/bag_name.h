/*---
description: 移動容器時，敘述裡要顯示的名稱：白甌繡過、題了字的包包寫成「原名稱 [ 名稱 ]」，其他東西就是原名稱。
design: docs/EMBROIDERY.md 第七節（使用者指示，2027-01-01：袋子多了容易搞錯，拿放時一併顯示籤牌）
rule: 由 get、put、drop、give 與家園儲物箱引入；直接讀包包上的 bag_label，已經在遊戲裡的包包不必更新就有效。
---*/
#ifndef __BAG_NAME_H__
#define __BAG_NAME_H__

private string bag_name(object ob)
{
    string label = ob->query("bag_label");

    return ob->name() + (stringp(label) && label != "" ? " [ " + label + " ]" : "");
}

#endif
