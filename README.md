# win32-common

Общий GPLv3-совместимый базовый код для приложений salaat-journal,
quran-offline, isnad-offline и salaat-guide.

Модули:
- `json.{h,cpp}` — строгий JSON-парсер/сериализатор;
- `atomic_file.{h,cpp}` — чтение/атомарная запись UTF-8 и каталоги;
- `text_util.{h,cpp}` — UTF-8/UTF-16 и trim;
- `search_text.{h,cpp}` — общий построитель сниппетов поиска.

Приложения подключают синхронизируемую вендоренную копию в
`third_party/win32-common/src`. После изменения исходников здесь выполните:

```bash
python3 tools/sync_common.py
```

Не редактируйте копии внутри каталогов приложений вручную.
