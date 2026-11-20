-- 把表格里的 <br> 转成 LaTeX 换行
function RawInline(el)
  if el.format:match('html') and el.text:match('^<br%s*/?>$') then
    return pandoc.RawInline('latex', [[\newline{}]])
  end
end
