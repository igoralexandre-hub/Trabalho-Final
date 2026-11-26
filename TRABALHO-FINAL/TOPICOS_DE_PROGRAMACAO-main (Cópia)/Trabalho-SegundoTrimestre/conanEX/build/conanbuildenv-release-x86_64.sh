script_folder="/home/discente/Downloads/TOPICOS_DE_PROGRAMACAO-main (Cópia)-20261112T165239Z-1-001/TOPICOS_DE_PROGRAMACAO-main (Cópia)/Trabalho-SegundoTrimestre/conanEX/build"
echo "echo Restoring environment" > "$script_folder/deactivate_conanbuildenv-release-x86_64.sh"
for v in 
do
   is_defined="true"
   value=$(printenv $v) || is_defined="" || true
   if [ -n "$value" ] || [ -n "$is_defined" ]
   then
       echo export "$v='$value'" >> "$script_folder/deactivate_conanbuildenv-release-x86_64.sh"
   else
       echo unset $v >> "$script_folder/deactivate_conanbuildenv-release-x86_64.sh"
   fi
done
